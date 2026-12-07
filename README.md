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

## Integrantes e Divisão de Tarefas

### **Gustavo Antônio Sales Estevão**
* **Estrutura Base e Renderização:** Configuração do OpenGL/GLUT (*double buffering*, loop a 60 FPS via `glutTimerFunc`, Z-Buffer, *Back-face Culling* e otimização do mapa com *Display Lists*).
* **Câmera e Movimentação:** Câmera FPS com mouse e teclado (`gluLookAt` com *yaw*/*pitch*), movimentação `WASD` normalizada, sistema de corrida com estamina/exaustão e colisão com deslizamento nas paredes.
* **Iluminação e Atmosfera:** Lanterna *spotlight* (`GL_LIGHT0`) acoplada à câmera, subdivisão de faces 16×16 para *Gouraud Shading*, neblina exponencial (`GL_EXP2`) e atalhos de *debug* (`L`, `G`, `C`).
* **Interface 2D (`interface.h`):** Projeção ortográfica (`gluOrtho2D`) para Menu inicial, HUD (barra de estamina e contador de chaves) e telas de Vitória e Game Over.
* **Mapas, Curvas e IA (`mapas.h`):** Criação dos 3 labirintos 15×15, sorteio de chaves, porta de saída, patrulha autônoma via curva **Catmull-Rom** e perseguição com *raycast* de linha de visão.
* **Integração e Organização:** Modularização do código em *headers* (`include/`), ajustes finais de áudio/gameplay e documentação (`README.md`).

### **Gutemberg Kauã Soares Gomes**
* **Modelagem Hierárquica e Animação (`drawKrampus`):** Construção do modelo 3D articulado do Krampus com 24 juntas encadeadas (`glPushMatrix`/`glPopMatrix`), sombreamento *flat* e animação procedural por senoides.
* **Texturas (`texturas.h`):** Carregamento de texturas externas via `stb_image.h` (chão, paredes e céu) e gerador de texturas procedurais com ruído RGB (`makeProceduralTex`) para os materiais do Krampus.
* **Ambiente (`ambiente.h`):** Sistema de partículas de neve infinita com aritmética modular e *skybox* esférica (`gluSphere`).
* **Áudio (`audio.h`):** Implementação base do sistema sonoro com `miniaudio.h`, incluindo trilha/efeitos 2D, variação de *pitch* nos passos e áudio espacial 3D atenuado para o Krampus. 
