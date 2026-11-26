# Terra ao redor do Sol — OpenGL 3D

Trabalho de Computação Gráfica desenvolvido em C++. O programa simula a translação da Terra ao redor do Sol e sua rotação sobre o próprio eixo.

A cena utiliza esferas com cores sólidas e linhas, sem iluminação ou texturas. Os tamanhos e as velocidades são ilustrativos, sem escala real.

## Bibliotecas

- **OpenGL:** desenho dos objetos, transformações e teste de profundidade.
- **FreeGLUT:** janela, esferas, teclado e atualização da animação.
- **GLU:** configuração da câmera e da perspectiva.
- **cmath:** cálculos matemáticos da órbita e dos ângulos.
- **cstdlib:** encerramento do programa.

## Organização do código

- `desenharSol()` e `desenharTerra()`: desenham as esferas.
- `desenharOrbita()`: cria a trajetória circular com seno e cosseno.
- `desenhar()`: posiciona a câmera e os objetos usando rotação e translação.
- `redimensionar()`: ajusta a projeção ao tamanho da janela.
- `atualizar()`: modifica os ângulos conforme o tempo decorrido.
- `teclado()`: trata as teclas pressionadas.
- `main()`: inicializa o programa e registra as funções de eventos.

## Como executar no Windows

Com o MSYS2 instalado, abra o terminal **MSYS2 UCRT64**. Instale o compilador e o FreeGLUT, caso ainda não estejam disponíveis:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
```

No terminal, acesse a pasta que contém `terra_sol_3d.cpp`. Compile e execute:

```bash
g++ terra_sol_3d.cpp -o terra_sol_3d.exe -lfreeglut -lopengl32 -lglu32
./terra_sol_3d.exe
```

## Controles

| Tecla | Ação |
|---|---|
| Espaço | Pausar ou continuar |
| R | Reiniciar os ângulos dos movimentos |
| Esc | Fechar o programa |
