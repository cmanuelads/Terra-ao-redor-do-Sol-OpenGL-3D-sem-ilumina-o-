# Trabalho 05 — Iluminação

Adaptação do Trabalho 04: simulação da Terra ao redor do Sol em C++ com OpenGL e FreeGLUT, agora com iluminação. Foram mantidos a órbita, a câmera, os movimentos e os controles anteriores.

## O que foi acrescentado

A função `configurarIluminacao()` configura `GL_LIGHT0` como a fonte de luz. Sua posição é definida em `desenhar()`, no centro do Sol, depois da câmera e antes dos movimentos da Terra. O quarto componente da posição vale 1, indicando uma luz pontual.

- **Ambiente:** mantém uma pequena luminosidade no lado escuro.
- **Difusa:** ilumina principalmente a superfície voltada para o Sol.
- **Especular:** produz um reflexo brilhante, controlado pelo material e por `GL_SHININESS`.

`GL_LIGHTING` ativa os cálculos de iluminação. `GL_COLOR_MATERIAL` permite manter as cores definidas com `glColor3f`. As esferas do FreeGLUT fornecem as normais usadas nesses cálculos. `GL_NORMALIZE` mantém essas normais unitárias.

O Sol e a órbita são desenhados com a iluminação desativada para manter suas cores visíveis. A esfera do Sol não emite luz por si só: quem ilumina a Terra é `GL_LIGHT0`. Não há sombras projetadas, texturas ou escala astronômica real.

## Executar no Windows

Use o terminal **MSYS2 UCRT64**. Se necessário, instale as dependências:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut
```

Entre na pasta extraída que contém `terra_sol_3d.cpp`. Compile e execute:

```bash
g++ terra_sol_3d.cpp -o terra_sol_iluminacao.exe -lfreeglut -lopengl32 -lglu32
./terra_sol_iluminacao.exe
```

## Controles

| Tecla | Ação |
|---|---|
| Espaço | Pausar ou continuar |
| L | Alternar entre com e sem iluminação |
| R | Reiniciar os ângulos dos movimentos |
| Esc | Fechar |

Para observar a diferença, pause com Espaço e alterne a iluminação com L.

## Bibliotecas

OpenGL (desenho e iluminação), FreeGLUT (janela, eventos e esferas), GLU (câmera e perspectiva), `cmath` (cálculos) e `cstdlib` (encerramento).
