// MU Control: painel para ligar, parar e vigiar os servidores. Fica em C:\MuServer.
// Nao acessa a internet e nao mexe no registro. Para parar, encerra os processos direto, sem janela de confirmacao.
using System;
using System.Collections.Generic;
using System.Diagnostics;
using System.Drawing;
using System.Drawing.Drawing2D;
using System.IO;
using System.Linq;
using System.Net.NetworkInformation;
using System.ServiceProcess;
using System.Text;
using System.Windows.Forms;

static class Theme
{
    public static readonly Color Back = Color.FromArgb(13, 15, 22);
    public static readonly Color Panel = Color.FromArgb(22, 26, 37);
    public static readonly Color PanelHi = Color.FromArgb(31, 36, 51);
    public static readonly Color Line = Color.FromArgb(44, 51, 71);
    public static readonly Color Text = Color.FromArgb(232, 235, 242);
    public static readonly Color Dim = Color.FromArgb(132, 141, 164);
    public static readonly Color Gold = Color.FromArgb(240, 185, 70);
    public static readonly Color Green = Color.FromArgb(62, 207, 130);
    public static readonly Color Red = Color.FromArgb(236, 88, 96);
    public static readonly Color Amber = Color.FromArgb(245, 158, 66);
    public static readonly Color Blue = Color.FromArgb(78, 148, 255);

    public static Button Button(string text, Color color, int w, int h)
    {
        var b = new Button();
        b.Text = text;
        b.Size = new Size(w, h);
        b.FlatStyle = FlatStyle.Flat;
        b.FlatAppearance.BorderColor = color;
        b.FlatAppearance.BorderSize = 1;
        b.FlatAppearance.MouseOverBackColor = Color.FromArgb(60, color);
        b.BackColor = PanelHi;
        b.ForeColor = color;
        b.Font = new Font("Segoe UI Semibold", 9f);
        b.Cursor = Cursors.Hand;
        return b;
    }
}

enum State { Stopped, Starting, Ready, Stopping, Error }

class Server : Panel
{
    public readonly string Folder, Title, Pattern;
    public readonly int Port;
    public State Status = State.Stopped;
    public Process Proc;
    public DateTime Since;
    public bool Wanted;                       // o usuario quer este servidor ligado
    public readonly List<DateTime> Restarts = new List<DateTime>();
    public readonly CheckBox Include = new CheckBox();
    public readonly ComboBox Exe = new ComboBox();
    public readonly Button Start, Stop, Log;
    string info = "";
    readonly string root;

    public Server(string root, string folder, string title, string pattern, int port, bool include)
    {
        this.root = root; Folder = folder; Title = title; Pattern = pattern; Port = port;
        Size = new Size(900, 72);
        Margin = new Padding(0, 0, 0, 8);
        BackColor = Theme.Panel;
        DoubleBuffered = true;

        Include.Checked = include;
        Include.SetBounds(20, 27, 18, 18);
        Controls.Add(Include);

        Exe.DropDownStyle = ComboBoxStyle.DropDownList;
        Exe.FlatStyle = FlatStyle.Flat;
        Exe.BackColor = Theme.PanelHi;
        Exe.ForeColor = Theme.Text;
        Exe.SetBounds(385, 24, 230, 24);
        Controls.Add(Exe);

        Start = Theme.Button("LIGAR", Theme.Green, 78, 32);
        Stop = Theme.Button("PARAR", Theme.Red, 78, 32);
        Log = Theme.Button("LOG", Theme.Blue, 62, 32);
        Start.Location = new Point(635, 20);
        Stop.Location = new Point(721, 20);
        Log.Location = new Point(807, 20);
        Controls.Add(Start); Controls.Add(Stop); Controls.Add(Log);
        RefreshExes();
    }

    public string Dir { get { return Path.Combine(root, Folder); } }
    public string ExePath { get { return Exe.SelectedItem == null ? null : Path.Combine(Dir, (string)Exe.SelectedItem); } }

    public void RefreshExes()
    {
        var current = Exe.SelectedItem as string;
        var names = Directory.Exists(Dir)
            ? Directory.GetFiles(Dir, Pattern).Select(Path.GetFileName).OrderBy(n => n).ToArray()
            : new string[0];
        if (names.SequenceEqual(Exe.Items.Cast<string>())) return;
        Exe.Items.Clear();
        Exe.Items.AddRange(names);
        if (current != null && names.Contains(current)) Exe.SelectedItem = current;
        else if (names.Length > 0) Exe.SelectedIndex = 0;
    }

    public void SetState(State state, string text)
    {
        if (state != Status && state == State.Ready) Since = DateTime.Now;
        Status = state;
        info = text;
        Start.Enabled = state == State.Stopped || state == State.Error;
        Stop.Enabled = Proc != null;
        Exe.Enabled = Proc == null;
        Invalidate();
    }

    Color StateColor()
    {
        switch (Status)
        {
            case State.Ready: return Theme.Green;
            case State.Starting: return Theme.Amber;
            case State.Stopping: return Theme.Amber;
            case State.Error: return Theme.Red;
            default: return Theme.Dim;
        }
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        base.OnPaint(e);
        var g = e.Graphics;
        g.SmoothingMode = SmoothingMode.AntiAlias;
        var color = StateColor();
        using (var b = new SolidBrush(color)) g.FillRectangle(b, 0, 0, 4, Height);
        using (var glow = new SolidBrush(Color.FromArgb(55, color))) g.FillEllipse(glow, 49, 25, 22, 22);
        using (var dot = new SolidBrush(color)) g.FillEllipse(dot, 54, 30, 12, 12);
        using (var f = new Font("Segoe UI Semibold", 11.5f))
        using (var b = new SolidBrush(Theme.Text)) g.DrawString(Title, f, b, 84, 13);
        using (var f = new Font("Segoe UI", 8.5f))
        using (var b = new SolidBrush(Status == State.Error ? Theme.Red : Theme.Dim))
            g.DrawString(info.Length > 0 ? info : "porta " + Port, f, b, 85, 40);
        using (var p = new Pen(Theme.Line)) g.DrawRectangle(p, 0, 0, Width - 1, Height - 1);
    }
}

class MainForm : Form
{
    readonly string root = AppDomain.CurrentDomain.BaseDirectory;
    readonly List<Server> servers = new List<Server>();
    readonly FlowLayoutPanel list = new FlowLayoutPanel();
    readonly RichTextBox console = new RichTextBox();
    readonly CheckBox autoRestart = new CheckBox();
    readonly Timer timer = new Timer();
    readonly Label sql = new Label();
    readonly Button startAll, stopAll;
    readonly Queue<Server> startQueue = new Queue<Server>();
    readonly Queue<Server> stopQueue = new Queue<Server>();
    Server starting, stopping;
    DateTime startedAt, stoppedAt;
    int tick;

    public MainForm()
    {
        Text = "MU Control";
        try { Icon = System.Drawing.Icon.ExtractAssociatedIcon(Application.ExecutablePath); } catch { }
        ClientSize = new Size(948, 730);
        FormBorderStyle = FormBorderStyle.FixedSingle;
        MaximizeBox = false;
        StartPosition = FormStartPosition.CenterScreen;
        BackColor = Theme.Back;
        ForeColor = Theme.Text;
        Font = new Font("Segoe UI", 9f);
        DoubleBuffered = true;

        startAll = Theme.Button("\u25B6  INICIAR TUDO", Theme.Gold, 170, 44);
        startAll.Location = new Point(578, 24);
        startAll.Font = new Font("Segoe UI", 10.5f, FontStyle.Bold);
        stopAll = Theme.Button("\u25A0  PARAR TUDO", Theme.Red, 162, 44);
        stopAll.Location = new Point(762, 24);
        stopAll.Font = startAll.Font;
        Controls.Add(startAll); Controls.Add(stopAll);

        list.SetBounds(24, 108, 924, 424);
        list.FlowDirection = FlowDirection.TopDown;
        list.WrapContents = false;
        list.AutoScroll = true;
        Controls.Add(list);

        autoRestart.Text = "Religar sozinho se um servidor cair";
        autoRestart.ForeColor = Theme.Text;
        autoRestart.SetBounds(26, 540, 260, 22);
        Controls.Add(autoRestart);

        sql.TextAlign = ContentAlignment.MiddleRight;
        sql.SetBounds(600, 540, 324, 22);
        Controls.Add(sql);

        console.SetBounds(24, 568, 900, 146);
        console.ReadOnly = true;
        console.BorderStyle = BorderStyle.None;
        console.BackColor = Theme.Panel;
        console.ForeColor = Theme.Dim;
        console.Font = new Font("Consolas", 9f);
        Controls.Add(console);

        // ordem de inicio: DataServers, ConnectServer, ChatServer (precisa do DataServer), GameServers. Tudo ligado por padrao.
        Add("1. DataServer", "DataServer", "IGC.DataServer*.exe", 56970, true);
        Add("1. DataServer_BattleCore", "DataServer BattleCore", "IGC.DataServer*.exe", 56770, true);
        Add("2. ConnectServer", "ConnectServer", "IGC.ConnectServer*.exe", 44405, true);
        Add("7. ChatServer", "ChatServer", "IGC.ChatServer*.exe", 56980, true);
        Add("3. GameServer_Regular", "GameServer Regular", "IGC.GameServer*.exe", 56900, true);
        Add("4. GameServer_Arca", "GameServer Arca", "IGC.GameServer*.exe", 56913, true);
        Add("5. GameServer_Siege", "GameServer Siege (CS)", "IGC.GameServer*.exe", 56914, true);
        Add("6. GameServer_Market", "GameServer Market", "IGC.GameServer*.exe", 56912, true);
        Add("8. GameServer_Instance", "GameServer Instance", "IGC.GameServer*.exe", 56915, true);
        Add("9. GameServer_BattleCore", "GameServer BattleCore", "IGC.GameServer*.exe", 56120, true);
        AddUnknownFolders();
        Load_();

        startAll.Click += (s, e) => StartAll();
        stopAll.Click += (s, e) => StopAll();
        timer.Interval = 1000;
        timer.Tick += (s, e) => Tick();
        timer.Start();
        FormClosing += (s, e) => Save_();
        Say("Painel aberto em " + root);
        Tick();
    }

    // qualquer pasta com um IGC*.exe que a lista acima nao conhece entra no fim, ligada, sem porta de teste (port 0)
    void AddUnknownFolders()
    {
        try
        {
            foreach (var dir in Directory.GetDirectories(root).OrderBy(d => d))
            {
                var name = Path.GetFileName(dir);
                if (servers.Any(x => string.Equals(x.Folder, name, StringComparison.OrdinalIgnoreCase))) continue;
                if (Directory.GetFiles(dir, "IGC*.exe").Length == 0) continue;
                Add(name, name, "IGC*.exe", 0, true);
            }
        }
        catch (Exception) { }
    }

    void Add(string folder, string title, string pattern, int port, bool include)
    {
        if (!Directory.Exists(Path.Combine(root, folder))) return;
        var s = new Server(root, folder, title, pattern, port, include);
        s.Start.Click += (o, e) => { s.Wanted = true; s.Restarts.Clear(); Enqueue(s); };
        s.Stop.Click += (o, e) => { s.Wanted = false; stopQueue.Enqueue(s); };
        s.Log.Click += (o, e) => OpenLog(s);
        s.SetState(State.Stopped, "");
        servers.Add(s);
        list.Controls.Add(s);
    }

    void Say(string text)
    {
        console.AppendText(DateTime.Now.ToString("HH:mm:ss") + "  " + text + "\n");
        console.ScrollToCaret();
    }

    void Enqueue(Server s)
    {
        if (s != starting && !startQueue.Contains(s) && s.Proc == null) startQueue.Enqueue(s);
    }

    void StartAll()
    {
        stopQueue.Clear();
        stopping = null;
        foreach (var s in servers.Where(x => x.Include.Checked))
        {
            s.Wanted = true;
            s.Restarts.Clear();
            Enqueue(s);
        }
        Save_();
    }

    void StopAll()
    {
        var running = servers.Where(x => x.Proc != null).Reverse().ToList();
        if (running.Count == 0) { Say("Nada ligado."); return; }
        startQueue.Clear();
        starting = null;
        // ordem inversa: GameServers, ConnectServer e por ultimo o DataServer, para salvar os personagens
        foreach (var s in running.OrderByDescending(x => servers.IndexOf(x))) { s.Wanted = false; stopQueue.Enqueue(s); }
    }

    static HashSet<int> Listening()
    {
        return new HashSet<int>(IPGlobalProperties.GetIPGlobalProperties().GetActiveTcpListeners().Select(p => p.Port));
    }

    static Process Find(string exePath)
    {
        if (exePath == null) return null;
        foreach (var p in Process.GetProcessesByName(Path.GetFileNameWithoutExtension(exePath)))
        {
            try { if (string.Equals(p.MainModule.FileName, exePath, StringComparison.OrdinalIgnoreCase)) return p; }
            catch (Exception) { }
        }
        return null;
    }

    void Tick()
    {
        tick++;
        var ports = Listening();

        foreach (var s in servers)
        {
            if (s.Proc != null && s.Proc.HasExited)
            {
                s.Proc = null;
                bool expected = s.Status == State.Stopping || !s.Wanted;
                if (s == starting) starting = null;
                if (expected) { s.SetState(State.Stopped, ""); Say(s.Title + " parado."); }
                else
                {
                    s.SetState(State.Error, "fechou sozinho - veja o LOG");
                    Say("ERRO: " + s.Title + " fechou sozinho.");
                    s.Restarts.RemoveAll(t => (DateTime.Now - t).TotalMinutes > 10);
                    if (autoRestart.Checked && s.Restarts.Count < 3)
                    {
                        s.Restarts.Add(DateTime.Now);
                        Say("Religando " + s.Title + " (" + s.Restarts.Count + "/3 em 10 min)...");
                        Enqueue(s);
                    }
                    else startQueue.Clear();
                }
            }

            if (s.Proc == null)
            {
                if (tick % 5 == 1) s.RefreshExes();
                var found = tick % 3 == 1 ? Find(s.ExePath) : null;
                if (found != null)
                {
                    s.Proc = found;
                    s.Wanted = true;
                    s.SetState(State.Starting, "ja estava aberto, conferindo...");
                }
            }

            if (s.Proc != null && s.Status != State.Stopping)
            {
                if (ports.Contains(s.Port) || (s.Port == 0 && AliveFor(s, 8)))
                {
                    if (s.Status != State.Ready) { s.SetState(State.Ready, ""); Say(s.Title + " pronto (porta " + s.Port + ")."); }
                    Describe(s);
                }
                else if (s.Status == State.Ready) s.SetState(State.Error, "porta " + s.Port + " fechou");
                else if (s != starting) s.SetState(s.Status == State.Error ? State.Error : State.Starting, "esperando a porta " + s.Port);
            }
        }

        DriveStart();
        DriveStop();
        if (tick % 5 == 1) CheckSql();
    }

    // sem porta para conferir (port 0): considera pronto se o programa continua aberto depois de alguns segundos
    static bool AliveFor(Server s, int seconds)
    {
        try { return !s.Proc.HasExited && (DateTime.Now - s.Proc.StartTime).TotalSeconds > seconds; }
        catch (Exception) { return false; }
    }

    void Describe(Server s)
    {
        try
        {
            s.Proc.Refresh();
            var up = DateTime.Now - s.Proc.StartTime;
            s.SetState(State.Ready, string.Format("porta {0}  |  PID {1}  |  {2} MB  |  no ar ha {3}{4:00}h{5:00}",
                s.Port, s.Proc.Id, s.Proc.WorkingSet64 / 1048576, up.Days > 0 ? up.Days + "d " : "", up.Hours, up.Minutes));
        }
        catch (Exception) { }
    }

    void DriveStart()
    {
        if (starting != null)
        {
            if (starting.Status == State.Ready) starting = null;
            else
            {
                int seconds = (int)(DateTime.Now - startedAt).TotalSeconds;
                if (seconds > 180)
                {
                    starting.SetState(State.Error, "3 minutos sem abrir a porta - veja o LOG");
                    Say("ERRO: " + starting.Title + " nao abriu a porta " + starting.Port + ". Parei a fila.");
                    starting = null;
                    startQueue.Clear();
                }
                else starting.SetState(State.Starting, "iniciando... " + seconds + "s");
            }
            return;
        }

        if (stopping != null || startQueue.Count == 0) return;
        var s = startQueue.Dequeue();
        if (s.Proc != null) return;

        var path = s.ExePath;
        if (path == null)
        {
            s.SetState(State.Error, "nenhum .exe encontrado na pasta");
            Say("ERRO: sem programa em " + s.Folder);
            startQueue.Clear();
            return;
        }

        try
        {
            var psi = new ProcessStartInfo(path);
            psi.WorkingDirectory = s.Dir;
            psi.UseShellExecute = true;
            psi.WindowStyle = ProcessWindowStyle.Minimized;
            s.Proc = Process.Start(psi);
            starting = s;
            startedAt = DateTime.Now;
            s.SetState(State.Starting, "iniciando...");
            Say("Abrindo " + s.Title + " (" + Path.GetFileName(path) + ")");
        }
        catch (Exception ex)
        {
            s.SetState(State.Error, ex.Message);
            Say("ERRO ao abrir " + s.Title + ": " + ex.Message);
            startQueue.Clear();
        }
    }

    void DriveStop()
    {
        if (stopping != null)
        {
            var s = stopping;
            if (s.Proc == null || s.Proc.HasExited) { stopping = null; return; }   // ja fechou: proximo da fila
            if ((DateTime.Now - stoppedAt).TotalSeconds < 2) return;
            // encerra direto, sem janela de confirmacao
            try { s.Proc.Kill(); Say("Encerrado: " + s.Title); }
            catch (Exception ex) { Say("Falha ao encerrar " + s.Title + ": " + ex.Message); }
            stopping = null;
            stoppedAt = DateTime.Now;
            return;
        }

        if (stopQueue.Count == 0) return;
        var next = stopQueue.Dequeue();
        if (next.Proc == null) return;
        stopping = next;
        stoppedAt = DateTime.Now;
        next.SetState(State.Stopping, "encerrando...");
        Say("Encerrando " + next.Title);
    }

    void CheckSql()
    {
        try
        {
            var found = ServiceController.GetServices().Where(x => x.ServiceName == "MSSQLSERVER" || x.ServiceName.StartsWith("MSSQL$")).ToList();
            bool up = found.Any(x => x.Status == ServiceControllerStatus.Running);
            sql.Text = found.Count == 0 ? "SQL Server: nao instalado" : up ? "\u25CF SQL Server rodando" : "\u25CF SQL Server PARADO";
            sql.ForeColor = up ? Theme.Green : Theme.Red;
        }
        catch (Exception) { sql.Text = ""; }
    }

    void OpenLog(Server s)
    {
        var files = new List<FileInfo>();
        foreach (var name in new[] { "LOG", "SQL_LOG" })
        {
            var dir = Path.Combine(s.Dir, name);
            if (Directory.Exists(dir)) files.AddRange(new DirectoryInfo(dir).GetFiles());
        }
        var newest = files.OrderByDescending(f => f.LastWriteTime).FirstOrDefault();
        if (newest == null) { Say(s.Title + " ainda nao tem log."); return; }
        Process.Start("notepad.exe", "\"" + newest.FullName + "\"");
    }

    string IniPath { get { return Path.Combine(root, "MuControl.ini"); } }

    void Load_()
    {
        if (!File.Exists(IniPath)) return;
        var saved = File.ReadAllLines(IniPath);
        // opcoes de uma versao antiga do painel guardavam "desligado" para servidores que agora entram por padrao: so respeita
        // a marcacao salva se ela veio desta versao
        bool current = saved.Any(l => l.StartsWith("versao|3"));
        foreach (var line in saved)
        {
            var p = line.Split('|');
            if (p[0] == "autorestart") { autoRestart.Checked = p.Length > 1 && p[1] == "1"; continue; }
            var s = servers.FirstOrDefault(x => x.Folder == p[0]);
            if (s == null || p.Length < 3) continue;
            if (current) s.Include.Checked = p[1] == "1";
            if (s.Exe.Items.Contains(p[2])) s.Exe.SelectedItem = p[2];
        }
    }

    void Save_()
    {
        var text = new List<string>();
        text.Add("versao|3");
        text.Add("autorestart|" + (autoRestart.Checked ? "1" : "0"));
        foreach (var s in servers) text.Add(s.Folder + "|" + (s.Include.Checked ? "1" : "0") + "|" + s.Exe.SelectedItem);
        try { File.WriteAllLines(IniPath, text.ToArray()); }
        catch (Exception ex) { Say("Nao consegui salvar as opcoes: " + ex.Message); }
    }

    protected override void OnPaint(PaintEventArgs e)
    {
        base.OnPaint(e);
        var g = e.Graphics;
        g.SmoothingMode = SmoothingMode.AntiAlias;
        var header = new Rectangle(0, 0, ClientSize.Width, 92);
        using (var b = new LinearGradientBrush(header, Color.FromArgb(46, 30, 62), Theme.Back, 12f)) g.FillRectangle(b, header);
        using (var p = new Pen(Theme.Gold, 2)) g.DrawLine(p, 0, 92, ClientSize.Width, 92);
        using (var f = new Font("Segoe UI", 22f, FontStyle.Bold))
        using (var b = new SolidBrush(Theme.Gold)) g.DrawString("MU CONTROL", f, b, 20, 16);
        using (var f = new Font("Segoe UI", 9f))
        using (var b = new SolidBrush(Theme.Dim)) g.DrawString("Season 22  |  marque o que entra no INICIAR TUDO", f, b, 25, 60);
        if (servers.Count == 0)
            using (var f = new Font("Segoe UI", 11f))
            using (var b = new SolidBrush(Theme.Red)) g.DrawString("Coloque este exe dentro de C:\\MuServer, ao lado das pastas dos servidores.", f, b, 30, 130);
    }

    [STAThread]
    static void Main()
    {
        bool first;
        using (new System.Threading.Mutex(true, "MuControlPanel", out first))
        {
            if (!first) { MessageBox.Show("O MU Control ja esta aberto."); return; }
            Application.EnableVisualStyles();
            Application.SetCompatibleTextRenderingDefault(false);
            Application.Run(new MainForm());
        }
    }
}
