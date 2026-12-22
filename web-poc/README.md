# PoC C++/WebAssembly

Cliente experimental isolado. Lê os recursos de `MuClient/Data` e `MuServer/Data` sem copiar nem alterar nada. Resultados em `docs/WEB_POC_RESULTADOS.md`.

## Preparar (uma vez)

Requer Node e Git Bash. O Emscripten fica em `.toolchain/`, fora do Git (testado com a versão 7.0.5):

    git clone --depth 1 https://github.com/emscripten-core/emsdk.git .toolchain/emsdk
    cd .toolchain/emsdk && python emsdk.py install 7.0.5 && python emsdk.py activate 7.0.5
    cd ../.. && npm install

## Usar

    npm run build     # gera dist/
    npm start         # http://localhost:8090, só neste computador
    npm test          # regras do servidor
    node dist/core_test.cjs ../MuClient/Data/Monster    # leitor de modelos

Medição no Chrome (feche outras abas da PoC): ligue o servidor com `POC_BASELINE` apontando para a pasta `motor` da versão anterior e rode `node tests/browser.mjs`.
