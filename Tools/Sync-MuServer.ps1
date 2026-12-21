param(
    [string]$Source = (Join-Path (Split-Path $PSScriptRoot -Parent) "MuServer"),
    [string]$Destination = "C:\MuServer",
    [switch]$Build,
    [switch]$VerifyOnly
)

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

function Resolve-MSBuildPath {
    $vswhere = Join-Path ${env:ProgramFiles(x86)} "Microsoft Visual Studio\Installer\vswhere.exe"
    if (Test-Path $vswhere) {
        $candidates = & $vswhere -all -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find "MSBuild\**\Bin\MSBuild.exe"
        foreach ($cand in $candidates) {
            if ($cand -and (Test-Path $cand)) {
                $msbuildRoot = Split-Path (Split-Path (Split-Path $cand -Parent) -Parent) -Parent
                $v143 = Get-ChildItem -Path (Join-Path $msbuildRoot "Microsoft\VC") -Filter "v143" -Directory -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
                if ($v143) {
                    return $cand
                }
            }
        }
    }

    $fallback = "C:\Program Files\Microsoft Visual Studio\18\Enterprise\MSBuild\Current\Bin\MSBuild.exe"
    if (Test-Path $fallback) {
        return $fallback
    }

    throw "MSBuild.exe com toolset v143 nao encontrado."
}

function Sync-ExeMirror {
    param(
        [string]$PrimaryExe,
        [string[]]$MirrorExes,
        [bool]$AllowCopy
    )

    if (-not (Test-Path -LiteralPath $PrimaryExe)) {
        return
    }

    $primaryHash = (Get-FileHash -LiteralPath $PrimaryExe -Algorithm SHA256).Hash
    foreach ($mirror in $MirrorExes) {
        $mirrorDir = Split-Path $mirror -Parent
        $needsCopy = -not (Test-Path -LiteralPath $mirror)
        if (-not $needsCopy) {
            $mirrorHash = (Get-FileHash -LiteralPath $mirror -Algorithm SHA256).Hash
            if ($mirrorHash -ne $primaryHash) {
                $needsCopy = $true
            }
        }

        if ($needsCopy -and $AllowCopy) {
            if (-not (Test-Path -LiteralPath $mirrorDir)) {
                New-Item -ItemType Directory -Path $mirrorDir -Force | Out-Null
            }
            Copy-Item -LiteralPath $PrimaryExe -Destination $mirror -Force
            Write-Host "  [ESPELHO EXE] Atualizado: $mirror"
        }
    }
}

$repoRoot = Split-Path $PSScriptRoot -Parent
$srcClean = (Resolve-Path $Source).Path.TrimEnd('\')
$dstClean = $Destination.TrimEnd('\')

$localSqlConfigRelPaths = @(
    "1. DataServer\config.ini",
    "1. DataServer_BattleCore\config.ini",
    "7. ChatServer\config.ini"
)
$localSqlKeys = @("User", "Pass", "Password", "SQLServerName", "Address")
$sqlPlaceholders = @("DB_USER", "DB_PASSWD", "SQL_INSTANCE\IP", "SQL_INSTANCE")
$utf8NoBom = New-Object System.Text.UTF8Encoding($false)

function Test-IsLocalSqlConfig {
    param([string]$RelPath)
    foreach ($p in $localSqlConfigRelPaths) {
        if ($RelPath -ieq $p) { return $true }
    }
    return $false
}

function Get-LocalSqlOverrides {
    param([string]$Path)
    $overrides = @{}
    if (-not (Test-Path -LiteralPath $Path)) { return $overrides }
    $text = [System.IO.File]::ReadAllText($Path, $utf8NoBom)
    foreach ($k in $localSqlKeys) {
        $pattern = "(?m)^[ \t]*" + [regex]::Escape($k) + "[ \t]*=[ \t]*([^\r\n]*)"
        $m = [regex]::Match($text, $pattern)
        if ($m.Success) {
            $val = $m.Groups[1].Value.Trim()
            if ($val -ne "" -and ($sqlPlaceholders -notcontains $val)) {
                $overrides[$k] = $m.Groups[1].Value
            }
        }
    }
    return $overrides
}

function Set-LocalSqlOverrides {
    param([string]$Path, [hashtable]$Overrides)
    if ($Overrides.Count -eq 0 -or -not (Test-Path -LiteralPath $Path)) { return $false }
    $text = [System.IO.File]::ReadAllText($Path, $utf8NoBom)
    $changed = $false
    foreach ($k in $Overrides.Keys) {
        $pattern = "(?m)^([ \t]*" + [regex]::Escape($k) + "[ \t]*=[ \t]*)([^\r\n]*)"
        if ($text -match $pattern) {
            $targetVal = $Overrides[$k]
            $newText = [regex]::Replace($text, $pattern, {
                param($match)
                return $match.Groups[1].Value + $targetVal
            })
            if ($newText -ne $text) {
                $text = $newText
                $changed = $true
            }
        }
    }
    if ($changed) {
        [System.IO.File]::WriteAllText($Path, $text, $utf8NoBom)
    }
    return $changed
}

function Get-NormalizedIniHash {
    param([string]$Path)
    $text = [System.IO.File]::ReadAllText($Path, $utf8NoBom)
    foreach ($k in $localSqlKeys) {
        $pattern = "(?m)^([ \t]*" + [regex]::Escape($k) + "[ \t]*=[ \t]*)[^\r\n]*"
        $text = [regex]::Replace($text, $pattern, {
            param($match)
            return $match.Groups[1].Value + "__LOCAL_SQL__"
        })
    }
    $bytes = $utf8NoBom.GetBytes($text)
    $sha = [System.Security.Cryptography.SHA256]::Create()
    try {
        return [System.BitConverter]::ToString($sha.ComputeHash($bytes)).Replace("-", "")
    } finally {
        $sha.Dispose()
    }
}

$savedSqlOverrides = @{}
foreach ($relCfg in $localSqlConfigRelPaths) {
    $dstCfg = Join-Path $dstClean $relCfg
    $ov = Get-LocalSqlOverrides -Path $dstCfg
    if ($ov.Count -gt 0) {
        $savedSqlOverrides[$relCfg] = $ov
    }
}

if (-not (Test-Path $srcClean)) {
    Write-Error "Pasta de origem nao encontrada: $srcClean"
    exit 1
}

if ($Build) {
    if ($VerifyOnly) {
        Write-Error "Nao e possivel combinar -Build e -VerifyOnly."
        exit 1
    }

    $msbuild = Resolve-MSBuildPath
    Write-Host "=== Compilando projetos do servidor (Release|x64) ==="
    Write-Host "MSBuild: $msbuild"

    $projects = @(
        "zSources\DataServer\DataServer.vcxproj",
        "zSources\ConnectServer\ConnectServer.vcxproj",
        "zSources\ChatServer\ChatServer.vcxproj",
        "zSources\GameServer\GameServer.vcxproj"
    )

    foreach ($relProj in $projects) {
        $projPath = Join-Path $repoRoot $relProj
        Write-Host "`n-> Compilando $relProj ..."
        & $msbuild $projPath /m /p:Configuration=Release /p:Platform=x64
        if ($LASTEXITCODE -ne 0) {
            Write-Error "Falha na compilacao de $relProj (exit code $LASTEXITCODE)."
            exit $LASTEXITCODE
        }
    }
}

if (-not $VerifyOnly) {
    if (-not (Test-Path $dstClean)) {
        New-Item -ItemType Directory -Path $dstClean -Force | Out-Null
    }

    Write-Host "`n=== Sincronizando dados de '$srcClean' para '$dstClean' ==="
    & robocopy "$srcClean" "$dstClean" /E /FFT /R:2 /W:1 /NP /NFL /NDL | Out-Null
    $rcExit = $LASTEXITCODE
    if ($rcExit -ge 8) {
        Write-Error "Robocopy falhou com codigo $rcExit."
        exit 1
    }
    Write-Host "Robocopy concluido (codigo $rcExit)."

    foreach ($relCfg in $savedSqlOverrides.Keys) {
        $dstCfg = Join-Path $dstClean $relCfg
        $applied = Set-LocalSqlOverrides -Path $dstCfg -Overrides $savedSqlOverrides[$relCfg]
        if ($applied) {
            Write-Host "  [SQL LOCAL PRESERVADO] $relCfg"
        }
    }
}

# Garantir espelhos dos .exe primarios em C:\MuServer
$dsPrimary = Join-Path $dstClean "1. DataServer\IGC.DataServer.exe"
$dsMirrors = @(
    (Join-Path $dstClean "1. DataServer_BattleCore\IGC.DataServer.exe")
)
Sync-ExeMirror -PrimaryExe $dsPrimary -MirrorExes $dsMirrors -AllowCopy (-not $VerifyOnly)

$gsPrimary = Join-Path $dstClean "3. GameServer_Regular\IGC.GameServer_R.exe"
$gsMirrors = @(
    (Join-Path $dstClean "4. GameServer_Arca\IGC.GameServer_R.exe"),
    (Join-Path $dstClean "5. GameServer_Siege\IGC.GameServer_R.exe"),
    (Join-Path $dstClean "6. GameServer_Market\IGC.GameServer_R.exe"),
    (Join-Path $dstClean "8. GameServer_Instance\IGC.GameServer_R.exe"),
    (Join-Path $dstClean "9. GameServer_BattleCore\IGC.GameServer_R.exe")
)
Sync-ExeMirror -PrimaryExe $gsPrimary -MirrorExes $gsMirrors -AllowCopy (-not $VerifyOnly)

Write-Host "`n=== Verificando integridade dos arquivos (SHA-256) ==="
$srcFiles = Get-ChildItem -Path $srcClean -Recurse -File
$verifiedCount = 0
$repairedCount = 0
$missingCount = 0
$mismatchCount = 0

foreach ($srcFile in $srcFiles) {
    $relPath = $srcFile.FullName.Substring($srcClean.Length + 1)
    $dstFile = Join-Path $dstClean $relPath

    if (-not (Test-Path -LiteralPath $dstFile)) {
        if (-not $VerifyOnly) {
            $dstParent = Split-Path $dstFile -Parent
            if (-not (Test-Path -LiteralPath $dstParent)) {
                New-Item -ItemType Directory -Path $dstParent -Force | Out-Null
            }
            Copy-Item -LiteralPath $srcFile.FullName -Destination $dstFile -Force
            $repairedCount++
        }
    }

    if (-not (Test-Path -LiteralPath $dstFile)) {
        Write-Warning "AUSENTE: $relPath"
        $missingCount++
        continue
    }

    $isLocalSql = Test-IsLocalSqlConfig -RelPath $relPath
    if ($isLocalSql) {
        $srcHash = Get-NormalizedIniHash -Path $srcFile.FullName
        $dstHash = Get-NormalizedIniHash -Path $dstFile
    } else {
        $srcHash = (Get-FileHash -LiteralPath $srcFile.FullName -Algorithm SHA256).Hash
        $dstHash = (Get-FileHash -LiteralPath $dstFile -Algorithm SHA256).Hash
    }

    if ($srcHash -ne $dstHash -and -not $VerifyOnly) {
        Copy-Item -LiteralPath $srcFile.FullName -Destination $dstFile -Force
        if ($isLocalSql -and $savedSqlOverrides.ContainsKey($relPath)) {
            [void](Set-LocalSqlOverrides -Path $dstFile -Overrides $savedSqlOverrides[$relPath])
            Write-Host "  [SQL LOCAL PRESERVADO] $relPath"
        }
        if ($isLocalSql) {
            $dstHash = Get-NormalizedIniHash -Path $dstFile
        } else {
            $dstHash = (Get-FileHash -LiteralPath $dstFile -Algorithm SHA256).Hash
        }
        if ($srcHash -eq $dstHash) {
            $repairedCount++
        }
    }

    if ($srcHash -ne $dstHash) {
        Write-Warning "DIVERGENTE: $relPath"
        $mismatchCount++
    } else {
        $verifiedCount++
    }
}

Write-Host "`n=== Verificando executaveis em '$dstClean' ==="
$expectedExes = @(
    @{ Rel = "1. DataServer\IGC.DataServer.exe"; Group = "DataServer" },
    @{ Rel = "1. DataServer_BattleCore\IGC.DataServer.exe"; Group = "DataServer" },
    @{ Rel = "2. ConnectServer\IGC.ConnectServer.exe"; Group = "ConnectServer" },
    @{ Rel = "3. GameServer_Regular\IGC.GameServer_R.exe"; Group = "GameServer" },
    @{ Rel = "4. GameServer_Arca\IGC.GameServer_R.exe"; Group = "GameServer" },
    @{ Rel = "5. GameServer_Siege\IGC.GameServer_R.exe"; Group = "GameServer" },
    @{ Rel = "6. GameServer_Market\IGC.GameServer_R.exe"; Group = "GameServer" },
    @{ Rel = "7. ChatServer\IGC.ChatServer.exe"; Group = "ChatServer" },
    @{ Rel = "8. GameServer_Instance\IGC.GameServer_R.exe"; Group = "GameServer" },
    @{ Rel = "9. GameServer_BattleCore\IGC.GameServer_R.exe"; Group = "GameServer" }
)

$exeInvalidCount = 0
$exeOkCount = 0
$groupHashes = @{}

foreach ($item in $expectedExes) {
    $fullExe = Join-Path $dstClean $item.Rel
    if (-not (Test-Path -LiteralPath $fullExe)) {
        Write-Warning "EXE AUSENTE: $($item.Rel)"
        $exeInvalidCount++
        continue
    }

    $info = Get-Item -LiteralPath $fullExe
    if ($info.Length -le 0) {
        Write-Warning "EXE VAZIO: $($item.Rel)"
        $exeInvalidCount++
        continue
    }

    $hash = (Get-FileHash -LiteralPath $fullExe -Algorithm SHA256).Hash
    $shortHash = $hash.Substring(0, 12)
    $sizeMB = [math]::Round($info.Length / 1MB, 2)

    if (-not $groupHashes.ContainsKey($item.Group)) {
        $groupHashes[$item.Group] = $hash
    } elseif ($groupHashes[$item.Group] -ne $hash) {
        Write-Warning "EXE DIVERGENTE NO GRUPO $($item.Group): $($item.Rel) ($shortHash)"
        $exeInvalidCount++
        continue
    }

    Write-Host ("  [OK] {0,-48} | {1,6} MB | SHA256:{2}" -f $item.Rel, $sizeMB, $shortHash)
    $exeOkCount++
}

Write-Host "`n=== Resumo da Verificacao ==="
Write-Host ("Arquivos de dados verificados : {0}/{1} (reparados: {2}, ausentes: {3}, divergentes: {4})" -f $verifiedCount, $srcFiles.Count, $repairedCount, $missingCount, $mismatchCount)
Write-Host ("Executaveis verificados       : {0}/{1} (invalidos/ausentes: {2})" -f $exeOkCount, $expectedExes.Count, $exeInvalidCount)

if ($missingCount -gt 0 -or $mismatchCount -gt 0 -or $exeInvalidCount -gt 0) {
    Write-Error "Verificacao falhou."
    exit 1
}

Write-Host "TUDO VERIFICADO COM SUCESSO em $dstClean"
exit 0
