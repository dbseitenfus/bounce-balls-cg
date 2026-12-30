# Bounce Balls

Jogo 2D de quebrar blocos feito em C++ com OpenGL e GLUT. Foi desenvolvido por Daniel Seitenfus como trabalho (T3) da disciplina de Computação Gráfica da UFSM, em maio de 2024.

<p align="center">
  <img src="docs/imagens/partida.gif" alt="Partida na fase 1: bolinhas quicando e quebrando blocos" width="450">
</p>

## Como jogar

Mova o mouse para mirar o canhão e clique para disparar. Cada bolinha que acerta um bloco tira 1 do número dele, e o bloco explode ao chegar a zero.

- Você começa com uma bolinha e ganha mais uma a cada turno.
- O turno termina quando todas as bolinhas saem pela parte de baixo da tela. Os blocos, então, descem uma linha.
- Destruir todos os blocos leva à próxima fase. São três fases.
- Se os blocos chegarem à base da tela, é fim de jogo.

A cor do bloco indica quantas batidas faltam: verde (até 10), amarelo (até 20), laranja-claro (até 30), laranja (até 50) e vermelho (até 80).

<p align="center">
  <img src="docs/imagens/tela-inicial.png" alt="Tela inicial com o logo, o botão Iniciar jogo e bolinhas coloridas" width="375">
  <img src="docs/imagens/fase-1.png" alt="Fase 1 com blocos numerados e a explosão de um bloco" width="375">
</p>

## Como compilar e executar

Execute o jogo sempre a partir da raiz do repositório, porque o logo é carregado de `images/logo.bmp`.

### Linux (Debian/Ubuntu)

```bash
sudo apt install g++ cmake freeglut3-dev libglu1-mesa-dev
cmake -S . -B build
cmake --build build
./build/bounce-balls
```

### Windows, com Code::Blocks

O projeto `canvasGlut.cbp` usa a freeglut que fica fora do repositório, em pastas vizinhas:

```text
pasta-qualquer/
├── bounce-balls-cg/   este repositório
├── include/GL/        cabeçalhos da freeglut
└── lib/               libfreeglut32.a, libopengl32.a e libglu32.a
```

Com as pastas no lugar, abra o `canvasGlut.cbp` e use *Build and run*. O executável é gerado em `../__bin/` e precisa encontrar a DLL da freeglut, na mesma pasta ou no `PATH`.

### Windows, com MSYS2

No terminal **MINGW64**:

```bash
pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-cmake mingw-w64-x86_64-ninja mingw-w64-x86_64-freeglut
cmake -S . -B build -G Ninja
cmake --build build
./build/bounce-balls.exe
```

## Conceitos de computação gráfica

| Conceito | Como aparece no jogo | Código |
| --- | --- | --- |
| Primitivas 2D | Blocos, círculos e linhas desenhados com OpenGL em projeção ortográfica | [`gl_canvas2d.cpp`](src/gl_canvas2d.cpp) |
| Vetores | Posição, direção, normalização e produto escalar | [`Vector2.h`](src/Vector2.h) |
| Detecção de colisão | Cada aresta é amostrada em pontos a cada 4 pixels, comparados com o raio da bolinha | [`Line.h`](src/Line.h) |
| Reflexão | A direção é refletida pela normal da aresta, com um cálculo próprio para os cantos | [`Ball.h`](src/Ball.h) |
| Animação por tempo | O deslocamento por quadro é a velocidade dividida pelo FPS | [`Frames.h`](src/Frames.h), [`Ball.h`](src/Ball.h) |
| Partículas | A explosão de um bloco lança 60 partículas em direções aleatórias | [`ExplosionAnimation.h`](src/ExplosionAnimation.h) |
| Imagens | Leitura de BMP de 24 bits e desenho pixel a pixel, com o branco transparente | [`bmp.cpp`](src/bmp.cpp), [`Image.h`](src/Image.h) |

## Organização do código

- [`main.cpp`](src/main.cpp) cria a janela e repassa o desenho e o mouse para a tela atual.
- [`ScreenManager.h`](src/ScreenManager.h) guarda a tela atual (início, jogo ou fim de jogo) em um *singleton*.
- [`GameRunner.h`](src/GameRunner.h) controla turnos, fases, disparos e colisões.
- [`Level.h`](src/Level.h) define os blocos de cada fase.
- [`Collider.h`](src/Collider.h) é a classe base de tudo em que a bolinha bate: [`Line.h`](src/Line.h) (paredes e arestas) e [`Square.h`](src/Square.h) (blocos).

## Limitações conhecidas

- Depois do fim de jogo ou da vitória, não dá para começar uma nova partida. É preciso fechar e abrir o jogo.
- Com FPS baixo, algumas bolinhas podem atravessar as paredes laterais.
- Compilado em modo Debug, o jogo pode fechar ao destruir o último bloco da tela. O CMake usa Release por padrão.
- Ao redimensionar a janela, a área do jogo continua com 750x750 pixels.

## Créditos

A biblioteca Canvas2D (`gl_canvas2d`), o leitor de BMP (`Bmp`) e o contador de FPS (`Frames`) são de Cesar Tadeu Pozzer (UFSM), com adaptações feitas para este trabalho.
