# Labirinto de Terror 3D — Projeto de Computação Gráfica

Jogo de exploração e terror em primeira pessoa desenvolvido em **C++** com **OpenGL 2.1 (pipeline fixo)** e **GLUT**, como projeto final da disciplina de Computação Gráfica.

## 👥 Integrantes
* **Gustavo Antônio Sales Estevão**
* **Gutemberg Kauã Soares Gomes**

---

## 📋 Requisitos da Disciplina (Status)

- [x] **OpenGL / GLUT:** Estrutura base com *double buffering* (`GLUT_DOUBLE`), loop de atualização a 60 FPS (`glutTimerFunc`) e otimização de geometria estática via *Display Lists* (`glNewList` / `glCallList`).
- [x] **Visualização 3D:** Projeção perspectiva (`gluPerspective`), câmera em primeira pessoa controlada por teclado e mouse (`gluLookAt` com controle de *yaw* e *pitch*) e projeção ortográfica 2D (`gluOrtho2D`) para Menu e HUD.
- [x] **Visibilidade e Culling:** Remoção de superfícies ocultas com *Z-Buffer* (`GL_DEPTH_TEST`) e descarte de faces traseiras com *Back-face Culling* (`GL_CULL_FACE`).
- [x] **Iluminação e Sombreamento:** Iluminação ambiente controlada, lanterna tipo *spotlight* acoplada à câmera (`GL_LIGHT0`), atenuação por distância, neblina exponencial (`GL_FOG`) e subdivisão de faces em malha para suavização do *Gouraud Shading*.
- [ ] **Texturas:** *(Em andamento)* Aplicação de texturas nas paredes, chão e teto com `GL_MODULATE`.
- [ ] **Curvas Paramétricas:** *(Em andamento)* Movimentação autônoma do monstro patrulhando o labirinto através de uma curva *Catmull-Rom*.

---

## ✨ Funcionalidades Implementadas até o Momento
* **Menu e Estados de Jogo:** O jogo inicia pausado com o cursor livre; ao clicar ou pressionar `Enter`, o mouse é travado e ocultado no estilo FPS.
* **Movimentação Suave (60 FPS):** Controle com `W A S D` normalizado (mesma velocidade na diagonal) e câmera livre com o mouse (*pitch* travado em ±89°).
* **Corrida e Estamina:** Sistema de corrida segurando `Espaço` com barra de estamina no HUD e mecânica de exaustão (trava a corrida até recuperar 25% caso zere).
* **Labirinto 3D com Colisão:** Mapa gerado a partir de matriz `10x10` com detecção de colisão por raio e deslizamento suave nas paredes.
* **Atmosfera de Terror:** Cenário escuro, foco de lanterna funcional mesmo a curta distância e neblina densa.

---

## Próximos Passos

- [ ] Adicionar chaves coletáveis espalhadas pelo labirinto e porta de saída.
- [ ] Implementar o monstro patrulhando via curva paramétrica (Catmull-Rom) + atalho para visualizar a curva.
- [ ] Criar telas de Vitória e Game Over.
- [ ] Carregar e aplicar texturas nas paredes, chão e teto.
- [ ] ???.

---

## 🎮 Controles

| Tecla / Ação | Função |
| :--- | :--- |
| **`W` `A` `S` `D`** | Movimentar o personagem |
| **Mouse** | Olhar ao redor (horizontal e vertical) |
| **`Espaço` (segurar)** | Correr (consome estamina) |
| **`Clique` / `Enter`** | Iniciar / retomar o jogo no Menu |
| **`ESC`** | Pausar (voltar ao Menu) ou fechar o jogo (se já estiver no Menu) |
| **`F`** | Ligar / desligar a lanterna |
| **`L`** | Modo *debug*: Acender / apagar a luz geral do mapa |
| **`G`** | Modo *debug*: Ligar / desligar a neblina |

---

## 🛠️ Como Compilar e Executar

### Linux (Ubuntu / Manjaro / WSL)
Certifique-se de ter o `g++` e o `freeglut` instalados e rode:
```bash
g++ jogo.cpp -o jogo -lGL -lGLU -lglut -lm && ./jogo
```

### Windows (MSYS2 — UCRT64)
Com `mingw-w64-ucrt-x86_64-gcc` e `mingw-w64-ucrt-x86_64-freeglut` instalados, rode no terminal MSYS2 UCRT64:
```bash
g++ jogo.cpp -o jogo.exe -lfreeglut -lopengl32 -lglu32 && ./jogo.exe
```