![Gameplay](imagedemo.jpg)

# Noite do Krampus

Jogo 3D de terror e sobrevivência em primeira pessoa desenvolvido em **C++** com **OpenGL / FreeGLUT** para a disciplina de Computação Gráfica.

O objetivo é explorar um labirinto congelado no escuro usando apenas uma lanterna, coletar **3 chaves** espalhadas pelo mapa e alcançar a porta de saída antes que o **Krampus** te pegue.

---

## Funcionalidades Implementadas

* **Labirinto 3D (15×15):** 3 variações de mapa sorteadas a cada partida, compiladas em *Display List* para melhor desempenho.
* **Câmera em Primeira Pessoa:** movimentação com colisão AABB (deslizamento independente nos eixos X e Z) e controle de visão livre pelo mouse (`yaw` e `pitch`).
* **Iluminação e Atmosfera:**
  * Lanterna em formato de *spotlight* (`GL_LIGHT0`) fixa na câmera, com malha subdividida (16×16) nas paredes e no chão para suavizar o foco de luz.
  * Neblina exponencial (`GL_EXP2`), sistema de partículas de neve contínua em volta do jogador e *skybox* esférica.
* **Texturização:** carregamento de texturas de imagem (`stb_image`) para chão, paredes e céu, além de texturas procedurais geradas por ruído para o modelo do Krampus.
* **Inimigo Articulado e IA:**
  * Modelo 3D hierárquico do Krampus com animação de caminhada.
  * Patrulha suave por **curva fechada Catmull-Rom** e perseguição dinâmica ao jogador quando há linha de visão livre (*raycast* no grid).
* **Áudio 2D e 3D (`miniaudio`):** trilha de fundo, vento, passos com variação de pitch ao correr, efeitos sonoros (lanterna, chave, jumpscare, vitória) e áudio espacial 3D atenuado por distância no Krampus.
* **Interface 2D (Projeção Ortogonal):** menu inicial, telas de vitória/derrota, barra de estamina (com mecânica de exaustão) e contador de chaves no HUD.

---

## Controles

| Tecla / Ação | Função |
| :--- | :--- |
| **W, A, S, D** | Movimentar |
| **Mouse** | Olhar ao redor |
| **Espaço** | Correr (consome estamina) |
| **F** | Ligar / desligar lanterna |
| **ESC** | Pausar / voltar ao menu (ou sair se já estiver no menu) |
| **ENTER / Clique** | Iniciar ou reiniciar partida no menu |
| **L** | *(Debug)* Alternar iluminação geral do mapa |
| **G** | *(Debug)* Alternar neblina |
| **C** | *(Debug)* Exibir / ocultar a curva Catmull-Rom de patrulha |

---

## Estrutura do Projeto

```text
.
├── jogo.cpp          # Loop principal, callbacks do GLUT, câmera e lógica do jogo
├── include/
  ├── globais.h         # Constantes, structs e variáveis globais compartilhadas
  ├── mapas.h           # Matrizes 15x15, Catmull-Rom, colisão, raycast e desenho do cenário
  ├── texturas.h        # Carregamento de imagens (stb_image) e texturas procedurais
  ├── ambiente.h        # Sistema de partículas de neve e skybox
  ├── audio.h           # Engine de áudio 2D/3D (miniaudio)
  ├── interface.h       # Menu e HUD em projeção ortogonal 2D
  └── drawKrampus.cpp   # Modelagem 3D articulada do Krampus
├── libs/
  ├── stb_image.h       # Biblioteca header-only para imagens
  └── miniaudio.h       # Biblioteca header-only para áudio
├── texturas/         # Imagens do chão, paredes e céu
└── sons/             # Arquivos de áudio (.wav / .mp3)
```

---

## Como Compilar e Executar

### Windows (MSYS2 / MinGW)
```bash
g++ jogo.cpp -o jogo.exe -lfreeglut -lopengl32 -lglu32 && ./jogo.exe
```

### Linux (GCC)
```bash
g++ jogo.cpp -o jogo -lGL -lGLU -lglut -lm -ldl -lpthread && ./jogo
```

## Grupo
* **Gustavo Antônio Sales Estevão** 
* **Gutemberg Kauã Soares Gomes**
