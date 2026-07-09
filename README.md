*Este projeto foi criado como parte do currículo da 42 por <seu_login_42>.*

# cub3D

## Descrição

`cub3D` é um raycaster em C, inspirado no Wolfenstein 3D, feito com a miniLibX.
O programa lê um arquivo de mapa `.cub` (texturas de cada parede, cor do chão
e do teto, e o labirinto em si) e desenha, em tempo real, uma visão em
primeira pessoa desse labirinto usando ray-casting (DDA).

Este projeto implementa apenas a parte **obrigatória** do subject: sem portas,
sprites, minimapa ou outros recursos de bônus. O código próprio está
organizado no menor número de arquivos possível respeitando a norma (no
máximo 5 funções por arquivo), e comentado linha a linha em português para
facilitar o estudo e a defesa do projeto.

## Instruções

Compilar:

```sh
make
```

Executar, passando um mapa `.cub` como único argumento:

```sh
./cub3D maps/valid.cub
```

Controles:

* `W` `A` `S` `D` — mover pelo labirinto
* Setas esquerda/direita — girar a câmera
* `ESC` ou o X da janela — fechar o jogo

Outros alvos do Makefile: `make clean`, `make fclean`, `make re`.

A miniLibX usada é a versão Linux/X11 (pasta `mlx/`), que precisa dos pacotes
`libx11-dev`, `libxext-dev` e `libbsd-dev` para compilar.

## Recursos

* [Tutorial completo de raycasting (Lode Vandevenne)](https://lodev.org/cgtutor/raycasting.html)
  — as texturas de parede (`textures/wall_1..4.xpm`) vêm do pacote de imagens
  gratuito que acompanha este tutorial clássico, convertido para `.xpm`
  (formato exigido pela miniLibX).
* [Wolfenstein 3D jogável no navegador](http://users.atw.hu/wolf3d/)
* [Raycasting em JS, engine em 265 linhas](http://www.playfuljs.com/a-first-person-engine-in-265-lines/)
* [minilibx-linux](https://github.com/42Paris/minilibx-linux)

### Uso de IA

Uma IA (Claude) foi usada para: revisar a conformidade do código com o
subject (mandatório), encontrar e corrigir bugs de inicialização e um
vazamento de memória, trocar a miniLibX de macOS/Swift para a
minilibx-linux (X11), simplificar e consolidar os arquivos-fonte (removendo
código morto e recursos de bônus não usados), e comentar o código linha a
linha em português para estudo. Todo o código gerado foi revisado e
compilado/testado antes de ser aceito.
