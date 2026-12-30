# Jogo da Velha OpenGL

Jogo de velha para dois jogadores locais, com interface 2D em OpenGL/FreeGLUT, animações de jogada, indicação da linha vencedora e efeitos sonoros.

## Requisitos

- Windows 10/11.
- MSYS2 UCRT64 com GCC, Make e FreeGLUT.

## Compilar e iniciar no Windows

Abra o terminal UCRT64 do MSYS2 nesta pasta do projeto:

```sh
mingw32-make
./jogovelha.exe
```

Também é possível usar PowerShell se `C:\msys64\ucrt64\bin` e `C:\msys64\usr\bin` estiverem no `PATH`:

```powershell
mingw32-make -f makefile
.\jogovelha.exe
```

## Controles

- Clique em uma casa vazia para jogar.
- Tecla `R`: iniciar uma nova partida.
- Tecla `Esc`: sair.

Os efeitos WAV são carregados de `assets/` pela pasta de trabalho do projeto.

## Estrutura

A lógica da partida está em `src/Game.cpp`; desenho, entrada e áudio ficam separados em `src/Renderer.cpp`, `src/Input.cpp` e `src/Audio.cpp`. Os diagramas de casos de uso e componentes estão em [`docs/uml`](docs/uml/).

## Testar a lógica do jogo

No terminal UCRT64 do MSYS2, compile e execute os testes sem abrir a janela:

```sh
g++ -std=c++11 -Wall -Wextra -Iinclude tests/game_logic_test.cpp src/Game.cpp -o /tmp/jogovelha-game-logic-test
/tmp/jogovelha-game-logic-test
```

No Windows, troque o caminho de saída por `jogovelha-game-logic-test.exe`.
Os testes cobrem reinício, as oito combinações de vitória, empate e estado
incompleto. O áudio e a atualização gráfica são substituídos por funções sem
efeito para que as regras sejam testadas sem abrir uma janela.
