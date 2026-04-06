/*
 * SNAKE INTELIGENTE - Versao com BFS v5.0
 * Windows Console com UTF-8 + Unicode + Emoji
 *
 * Compile: gcc snake_bfs_v5.c -o snake_bfs.exe
 * Requer: Windows com terminal moderno (Windows Terminal recomendado)
 *
 * ================================================================
 * MODIFICACOES v5.0:
 *
 * [MOD 1] MENU SOFISTICADO
 *         - Novo layout com fundo decorativo de grade animada
 *         - Arte ASCII maior e colorida com gradiente de cores
 *         - Versao e creditos no rodape
 *         - Separadores duplos com ornamentos nos cantos
 *         - High score destacado com coroa no menu
 *
 * [MOD 2] TELA DE RANKING TOP 10 POS-PARTIDA
 *         - Apos digitar o nome, exibe ranking completo ANTES do game over
 *         - Layout em colunas com medalhas para top 3 (ouro/prata/bronze)
 *         - Posicao do jogador atual destacada com fundo colorido
 *         - Barra de pontuacao proporcional para cada entrada
 *         - Separadores ornamentados entre posicoes
 *
 * [MOD 3] CABECA PAC-MAN
 *         - Cabeca da cobra usa emoji de Pac-Man (C)
 *         - No modo auto usa robo como antes
 *         - Boca "abre/fecha" alternando simbolo a cada movimento
 *
 * [MOD 4] CORPO DA COBRA MUDA DE COR A CADA NIVEL
 *         - snake_color_for_level() retorna cor diferente por nivel
 *         - Cicla entre 8 cores vibrantes
 *         - Cabeca, corpo e rabo usam a mesma cor do nivel
 *
 * [MOD 5] FRUTAS SE MOVEM APOS NIVEL 5
 *         - A cada FRUIT_MOVE_INTERVAL segundos, todas as frutas
 *           saltam para novas posicoes aleatorias validas
 *         - Timer reinicia ao pausar e ao subir de nivel
 *         - Animacao de "teletransporte" ao se mover
 *
 * [MOD 6] BONUS - RASTRO DE PARTICULAS
 *         - A cobra deixa um rastro de particulas coloridas
 *         - Particulas fadeiam apos alguns frames
 *         - Intensidade aumenta com a velocidade da cobra
 * ================================================================
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <conio.h>
#include <windows.h>

/* ========================= DIMENSOES ========================= */

#define WIDTH       50
#define HEIGHT      30
#define TOP          3

#define ARENA_LEFT   1
#define ARENA_RIGHT (ARENA_LEFT + WIDTH*2 + 1)

#define PANEL_X     (ARENA_RIGHT + 3)
#define PANEL_W     24

#define CON_COLS    (PANEL_X + PANEL_W + 2)
#define CON_ROWS    35

/* ========================= JOGO ========================= */

#define FRUIT_COUNT     6
#define MAX_SNAKE     800
#define MAX_RANKING    10   /* [MOD 2] Top 10 */
#define RANKING_FILE  "ranking.txt"
#define OBSTACLE_COUNT  20

#define INITIAL_SPEED  140
#define MIN_SPEED       50
#define LEVEL_STEP      80

/* [MOD 5] Intervalo (segundos) para mover frutas apos nivel 5 */
#define FRUIT_MOVE_INTERVAL 5

/* [MOD 6] Maximo de particulas no rastro */
#define MAX_PARTICLES  30

/* ========================= BFS ========================= */

#define BFS_MAX     (WIDTH * HEIGHT)

typedef struct { int x, y; } BfsNode;

BfsNode bfs_queue[BFS_MAX];
int     bfs_front = 0;
int     bfs_rear  = 0;

int     bfs_visited[WIDTH + 1][HEIGHT + 1];
BfsNode bfs_parent[WIDTH + 1][HEIGHT + 1];

BfsNode bfs_path[BFS_MAX];
int     bfs_path_len = 0;

BfsNode bfs_visited_cells[BFS_MAX];
int     bfs_visited_count = 0;

int dx[4] = { 1, -1, 0,  0 };
int dy[4] = { 0,  0, 1, -1 };

/* ========================= UNICODE / EMOJI ========================= */

/*
 * [MOD 3] Cabeca Pac-Man:
 *   Pac-Man aberto:   C  (letra C simula boca aberta)
 *   Pac-Man fechado:  O  (circulo, boca fechada)
 *   Usamos emojis que o terminal renderiza:
 */
#define SYM_HEAD_OPEN "\xE2\x96\xB7"  /* circulo amarelo (Pac-Man) */
#define SYM_HEAD_CLOSED  "\xE2\x96\xB7"  /* mesmo - alternamos cor    */
#define SYM_HEAD_AUTO    "\xE2\x96\xB7"  /* robo no modo auto         */

/* Corpo e rabo */
#define SYM_BODY      "\xE2\x96\xAC"      /* circulo preenchido        */
#define SYM_BODY_FAST    "\xE2\x96\xAC"       /* losango (velocidade alta) */
#define SYM_TAIL         "\xE2\x97\xA6"       /* circulo vazio (rabo)      */

/* Frutas */
#define SYM_APPLE        "\xF0\x9F\x8D\x8E"
#define SYM_GRAPE        "\xF0\x9F\x8D\x87"
#define SYM_CHERRY       "\xF0\x9F\x8D\x92"
#define SYM_STAR         "\xE2\xAD\x90"
#define SYM_GEM          "\xF0\x9F\x92\x8E"

/* HUD / efeitos */
#define SYM_PAUSE        "\xE2\x8F\xB8"
#define SYM_SKULL        "\xF0\x9F\x92\x80"
#define SYM_TROPHY       "\xF0\x9F\x8F\x86"
#define SYM_SPEED_SLOW   "\xF0\x9F\x90\xA2"
#define SYM_SPEED_MED    "\xF0\x9F\x9A\xB6"
#define SYM_SPEED_FAST   "\xF0\x9F\x9A\x80"
#define SYM_SPEED_INS    "\xE2\x9A\xA1"
#define SYM_CROWN        "\xF0\x9F\x91\x91"
#define SYM_CTRL         "\xF0\x9F\x8E\xAE"
#define SYM_FIRE         "\xF0\x9F\x94\xA5"
#define SYM_HEART        "\xE2\x9D\xA4"
#define SYM_ROBOT        "\xF0\x9F\xA4\x96"
#define SYM_BRAIN        "\xF0\x9F\xA7\xA0"
#define SYM_PATH         "\xC2\xB7"
#define SYM_OBSTACLE     "\xE2\x96\xA0"
#define SYM_MEDAL_GOLD   "\xF0\x9F\x8F\x85"  /* [MOD 2] medalha ouro   */
#define SYM_MEDAL_SILV   "\xF0\x9F\xA5\x88"  /* [MOD 2] medalha prata  */
#define SYM_MEDAL_BRNZ   "\xF0\x9F\xA5\x89"  /* [MOD 2] medalha bronze */
#define SYM_STAR_RANK    "\xE2\xAD\x90"       /* [MOD 2] estrela ranking */

/* [MOD 6] Particulas */
#define SYM_PART_1   "\xC2\xB7"   /* ponto pequeno */
#define SYM_PART_2   "\xE2\x80\xA2"  /* bullet */

/* Bordas simples */
#define BOX_TL   "\xE2\x94\x8C"
#define BOX_TR   "\xE2\x94\x90"
#define BOX_BL   "\xE2\x94\x94"
#define BOX_BR   "\xE2\x94\x98"
#define BOX_H    "\xE2\x94\x80"
#define BOX_V    "\xE2\x94\x82"
/* Bordas duplas */
#define BOX_TLH  "\xE2\x95\x94"
#define BOX_TRH  "\xE2\x95\x97"
#define BOX_BLH  "\xE2\x95\x9A"
#define BOX_BRH  "\xE2\x95\x9D"
#define BOX_DH   "\xE2\x95\x90"
#define BOX_DV   "\xE2\x95\x91"
#define BOX_LM   "\xE2\x95\xA0"
#define BOX_RM   "\xE2\x95\xA3"
#define BLOCK    "\xE2\x96\x93"
#define DOT_BG   "\xC2\xB7"

/* Barras de progresso */
#define BAR_FULL  "\xE2\x96\x88"
#define BAR_MED   "\xE2\x96\x93"
#define BAR_HALF  "\xE2\x96\x91"

/* ========================= CORES ========================= */
#define C_RESET      7
#define C_BORDER     11
#define C_PANEL      11
#define C_PANEL_HDR  14
#define C_PANEL_VAL  15
#define C_SCORE      14
#define C_LEVEL      10
#define C_TIME       13
#define C_SPEED      12
#define C_RECORD     10
#define C_RUNNING    10
#define C_PAUSED     12
#define C_BG         8
#define C_TITLE      14
#define C_NORMAL     7
#define C_FLASH      15
#define C_GAMEOVER   12
#define C_BEST       10
#define C_COMBO      12
#define C_BAR_FILL   10
#define C_BAR_EMPTY  8
#define C_BORDER_L1  11
#define C_BORDER_L2  10
#define C_BORDER_L3  14
#define C_BORDER_L4  12
#define C_BORDER_L5  13

/* Cores BFS */
#define C_BFS_PATH   9
#define C_BFS_VISIT  2
#define C_OBSTACLE   4
#define C_MODE_MAN   10
#define C_MODE_AUTO  9
#define C_BFS_INFO   3

/* [MOD 1] Cores do menu sofisticado */
#define C_MENU_FRAME   11   /* ciano claro - moldura externa */
#define C_MENU_INNER   14   /* amarelo - moldura interna     */
#define C_MENU_ACCENT  10   /* verde - acentos               */
#define C_MENU_DIM     8    /* cinza - decoracao de fundo    */
#define C_MENU_VERS    3    /* ciano escuro - versao         */

/* [MOD 2] Cores do ranking pos-partida */
#define C_RANK_GOLD    14   /* ouro  - 1o lugar  */
#define C_RANK_SILV    15   /* prata - 2o lugar  */
#define C_RANK_BRNZ    12   /* bronze - 3o lugar */
#define C_RANK_NORMAL  7    /* normal - demais   */
#define C_RANK_PLAYER  11   /* ciano - jogador atual */
#define C_RANK_BAR     9    /* azul - barra de score */

/* ========================= TIPOS ========================= */

typedef struct {
    int x, y;
} Segment;

typedef struct {
    int   x, y, value;
    const char *symbol;
    int   color, rarity;
} Fruit;

typedef struct {
    char name[32];
    int  score;
} RankEntry;

/*
 * [MOD 6] Estrutura de particula para o rastro da cobra
 * life: frames restantes de vida (decrementado a cada update)
 * sym: qual simbolo exibir
 */
typedef struct {
    int x, y;
    int life;      /* frames de vida restantes */
    int color;
    const char *sym;
} Particle;

typedef enum {
    STATE_MENU = 0,
    STATE_PLAYING,
    STATE_RANKING,         /* ranking acessado pelo menu */
    STATE_POSTRANK,        /* [MOD 2] ranking pos-partida */
    STATE_GAMEOVER,
    STATE_EXIT
} GameState;

typedef enum {
    DIR_UP = 0, DIR_RIGHT, DIR_DOWN, DIR_LEFT
} Direction;

/* ========================= GLOBAIS ========================= */

HANDLE hConsole;

Segment   snake[MAX_SNAKE];
Fruit     fruits[FRUIT_COUNT];
RankEntry ranking[MAX_RANKING];

Segment obstacles[OBSTACLE_COUNT];
int     obstacleCount = 0;

int snakeLen  = 0;
Direction dir     = DIR_RIGHT;
Direction nextDir = DIR_RIGHT;

int score         = 0;
int level         = 1;
int speedMs       = INITIAL_SPEED;
int paused        = 0;
int gameOver      = 0;
int fruitsEaten   = 0;
int comboCount    = 0;
int lastComboShow = -1;

/* [MOD 3] Contador para alternar boca do Pac-Man */
static int pacman_frame = 0;

/* [MOD 6] Array de particulas */
Particle particles[MAX_PARTICLES];
int      particleCount = 0;

int menuIndex      = 0;
int gameOverIndex  = 0;

static int menuNeedsRedraw     = 1;
static int menuLastIndex       = -1;
static int gameoverNeedsRedraw = 1;
static int gameoverLastIndex   = -1;
static int rankingNeedsRedraw  = 1;
static int postrankNeedsRedraw = 1; /* [MOD 2] */

time_t startTime;
time_t pauseStart;
int    pausedSeconds = 0;

static int lastElapsed = -1;
static int lastLevel   = -1;
static int lastScore   = -1;
static int lastFruits  = -1;
static int lastCombo   = -1;

int autoMode     = 0;
int showBfsPath  = 1;
int showBfsVisit = 0;

/* [MOD 5] Timer para mover frutas */
time_t fruit_move_timer = 0;

/* Nome do jogador atual (salvo para exibir no ranking pos-partida) */
char current_player_name[32] = "";

/* ========================= CONSOLE ========================= */

void gotoxy(int x, int y) {
    COORD c = { (SHORT)x, (SHORT)y };
    SetConsoleCursorPosition(hConsole, c);
}
void set_color(int color) { SetConsoleTextAttribute(hConsole, color); }
void hide_cursor(void) { CONSOLE_CURSOR_INFO ci={1,FALSE}; SetConsoleCursorInfo(hConsole,&ci); }
void show_cursor(void)  { CONSOLE_CURSOR_INFO ci={20,TRUE}; SetConsoleCursorInfo(hConsole,&ci); }
void clear_screen(void) { system("cls"); }

void write_at(int x, int y, int color, const char *text) {
    gotoxy(x, y); set_color(color); printf("%s", text); set_color(C_RESET); fflush(stdout);
}
void fill_spaces(int x, int y, int n) {
    gotoxy(x, y); for (int i=0;i<n;i++) putchar(' '); fflush(stdout);
}
void trim_newline(char *s) {
    size_t n = strlen(s);
    while (n > 0 && (s[n-1]=='\n'||s[n-1]=='\r')) s[--n]='\0';
}

/* ========================= CAIXAS UNICODE ========================= */

void draw_box_unicode(int left, int top, int right, int bottom, int color) {
    set_color(color);
    gotoxy(left, top);   printf("%s", BOX_TL);
    for (int x=left+1;x<right;x++) printf("%s", BOX_H);
    printf("%s", BOX_TR);
    for (int y=top+1;y<bottom;y++) { gotoxy(left,y); printf("%s",BOX_V); gotoxy(right,y); printf("%s",BOX_V); }
    gotoxy(left, bottom); printf("%s", BOX_BL);
    for (int x=left+1;x<right;x++) printf("%s", BOX_H);
    printf("%s", BOX_BR);
    set_color(C_RESET); fflush(stdout);
}

void draw_box_double(int left, int top, int right, int bottom, int color) {
    set_color(color);
    gotoxy(left, top);   printf("%s", BOX_TLH);
    for (int x=left+1;x<right;x++) printf("%s", BOX_DH);
    printf("%s", BOX_TRH);
    for (int y=top+1;y<bottom;y++) { gotoxy(left,y); printf("%s",BOX_DV); gotoxy(right,y); printf("%s",BOX_DV); }
    gotoxy(left, bottom); printf("%s", BOX_BLH);
    for (int x=left+1;x<right;x++) printf("%s", BOX_DH);
    printf("%s", BOX_BRH);
    set_color(C_RESET); fflush(stdout);
}

void draw_separator_double(int left, int y, int right, int color) {
    set_color(color); gotoxy(left,y); printf("%s",BOX_LM);
    for (int x=left+1;x<right;x++) printf("%s",BOX_DH);
    printf("%s",BOX_RM); set_color(C_RESET); fflush(stdout);
}

void clear_inside_box(int left, int top, int right, int bottom) {
    for (int y=top+1;y<bottom;y++) { gotoxy(left+1,y); for(int x=left+1;x<right;x++) putchar(' '); }
    fflush(stdout);
}

void print_centered_range(int left, int right, int y, int color, const char *text) {
    int w = right-left-1, len=(int)strlen(text);
    int x = left+1+(w-len)/2; if(x<left+1) x=left+1;
    write_at(x, y, color, text);
}

/* ========================= COR DE BORDA POR NIVEL ========================= */

int border_color_for_level(void) {
    switch (((level-1)%5)) {
        case 0: return C_BORDER_L1;
        case 1: return C_BORDER_L2;
        case 2: return C_BORDER_L3;
        case 3: return C_BORDER_L4;
        case 4: return C_BORDER_L5;
    }
    return C_BORDER_L1;
}

/*
 * [MOD 4] Cor do corpo da cobra por nivel
 * Cicla entre 8 cores vibrantes do console Windows
 * Chamada por draw_head, draw_body, draw_tail_seg
 */
int snake_color_for_level(void) {
    /* Tabela de cores: verde, amarelo, azul, rosa, ciano, vermelho, branco, laranja */
    int colors[] = { 10, 14, 9, 13, 11, 12, 15, 6 };
    return colors[(level - 1) % 8];
}

/* ========================= RANKING ========================= */

void load_ranking(int *count) {
    FILE *f = fopen(RANKING_FILE, "r");
    *count = 0;
    if (!f) return;
    while (*count < MAX_RANKING &&
           fscanf(f, "%31[^;];%d\n", ranking[*count].name, &ranking[*count].score) == 2)
        (*count)++;
    fclose(f);
}

void save_ranking(int count) {
    FILE *f = fopen(RANKING_FILE, "w");
    if (!f) return;
    for (int i=0;i<count;i++) fprintf(f,"%s;%d\n",ranking[i].name,ranking[i].score);
    fclose(f);
}

int best_score(void) {
    int count=0; load_ranking(&count);
    return count ? ranking[0].score : 0;
}

/*
 * [MOD 2] insert_ranking retorna a posicao que o jogador ficou (0-based)
 * ou -1 se nao entrou no ranking
 */
int insert_ranking(const char *name, int sc) {
    int count=0;
    load_ranking(&count);

    int entered_pos = -1;

    if (count < MAX_RANKING) {
        strncpy(ranking[count].name, name, 31);
        ranking[count].name[31]='\0';
        ranking[count].score=sc;
        count++;
        entered_pos = count - 1;
    } else if (sc > ranking[count-1].score) {
        strncpy(ranking[count-1].name, name, 31);
        ranking[count-1].name[31]='\0';
        ranking[count-1].score=sc;
        entered_pos = count - 1;
    }

    if (entered_pos < 0) return -1;

    /* Bubble sort para posicionar corretamente */
    for (int i=0;i<count-1;i++)
        for (int j=i+1;j<count;j++)
            if (ranking[j].score > ranking[i].score) {
                RankEntry t=ranking[i]; ranking[i]=ranking[j]; ranking[j]=t;
            }

    /* Descobre a posicao final do jogador */
    int final_pos = -1;
    for (int i=0;i<count;i++) {
        if (strcmp(ranking[i].name, name)==0 && ranking[i].score==sc) {
            final_pos = i; break;
        }
    }

    if (count > MAX_RANKING) count=MAX_RANKING;
    save_ranking(count);
    return final_pos;
}

/* ========================= UTIL ========================= */

int is_on_snake(int x, int y) {
    for (int i=0;i<snakeLen;i++) if(snake[i].x==x&&snake[i].y==y) return 1;
    return 0;
}
int is_obstacle(int x, int y) {
    for (int i=0;i<obstacleCount;i++) if(obstacles[i].x==x&&obstacles[i].y==y) return 1;
    return 0;
}
int fruit_at(int x, int y) {
    for (int i=0;i<FRUIT_COUNT;i++) if(fruits[i].x==x&&fruits[i].y==y) return i;
    return -1;
}
static int arena_col(int lx) { return ARENA_LEFT+1+(lx-1)*2; }

int is_free_for_bfs(int x, int y) {
    if (x<1||x>WIDTH||y<=TOP||y>=HEIGHT) return 0;
    if (is_obstacle(x,y)) return 0;
    for (int i=1;i<snakeLen;i++) if(snake[i].x==x&&snake[i].y==y) return 0;
    return 1;
}

/* ========================= BFS ========================= */

void bfs_enqueue(int x, int y) { bfs_queue[bfs_rear].x=x; bfs_queue[bfs_rear].y=y; bfs_rear++; }
BfsNode bfs_dequeue(void) { return bfs_queue[bfs_front++]; }

int run_bfs(int sx, int sy, int fx, int fy) {
    bfs_front=0; bfs_rear=0; bfs_path_len=0; bfs_visited_count=0;
    memset(bfs_visited,0,sizeof(bfs_visited));
    bfs_enqueue(sx,sy); bfs_visited[sx][sy]=1;
    bfs_visited_cells[bfs_visited_count].x=sx;
    bfs_visited_cells[bfs_visited_count].y=sy;
    bfs_visited_count++;

    while (bfs_front!=bfs_rear) {
        BfsNode cur=bfs_dequeue();
        if (cur.x==fx&&cur.y==fy) {
            BfsNode temp[BFS_MAX]; int tlen=0;
            BfsNode node={fx,fy};
            while (!(node.x==sx&&node.y==sy)) { temp[tlen++]=node; node=bfs_parent[node.x][node.y]; }
            bfs_path_len=0;
            for (int i=tlen-1;i>=0;i--) bfs_path[bfs_path_len++]=temp[i];
            return 1;
        }
        for (int i=0;i<4;i++) {
            int nx=cur.x+dx[i], ny=cur.y+dy[i];
            if (nx>=1&&ny>TOP&&nx<=WIDTH&&ny<HEIGHT&&!bfs_visited[nx][ny]&&is_free_for_bfs(nx,ny)) {
                bfs_enqueue(nx,ny); bfs_visited[nx][ny]=1; bfs_parent[nx][ny]=cur;
                if (bfs_visited_count<BFS_MAX) {
                    bfs_visited_cells[bfs_visited_count].x=nx;
                    bfs_visited_cells[bfs_visited_count].y=ny;
                    bfs_visited_count++;
                }
            }
        }
    }
    return 0;
}

int find_nearest_fruit_bfs(void) {
    int best_len=999999, best_idx=-1, best_plen=0, best_vcount=0;
    BfsNode best_path[BFS_MAX], best_vis[BFS_MAX];
    for (int i=0;i<FRUIT_COUNT;i++) {
        if (run_bfs(snake[0].x,snake[0].y,fruits[i].x,fruits[i].y)) {
            if (bfs_path_len<best_len) {
                best_len=bfs_path_len; best_idx=i;
                best_plen=bfs_path_len;
                memcpy(best_path,bfs_path,sizeof(BfsNode)*bfs_path_len);
                best_vcount=bfs_visited_count;
                memcpy(best_vis,bfs_visited_cells,sizeof(BfsNode)*bfs_visited_count);
            }
        }
    }
    if (best_idx>=0) {
        bfs_path_len=best_plen; memcpy(bfs_path,best_path,sizeof(BfsNode)*best_plen);
        bfs_visited_count=best_vcount; memcpy(bfs_visited_cells,best_vis,sizeof(BfsNode)*best_vcount);
        return 1;
    }
    bfs_path_len=0; bfs_visited_count=0; return 0;
}

int is_on_bfs_path(int x, int y) {
    for (int i=0;i<bfs_path_len;i++) if(bfs_path[i].x==x&&bfs_path[i].y==y) return 1;
    return 0;
}

/* ========================= BARRA DE PROGRESSO ========================= */

void draw_progress_bar(int x, int y, int bar_w, int value, int maxval) {
    if (maxval<=0) maxval=1;
    int filled=(value*bar_w)/maxval;
    if (filled>bar_w) filled=bar_w;
    gotoxy(x,y);
    set_color(C_BAR_FILL); for(int i=0;i<filled;i++) printf("%s",BAR_FULL);
    set_color(C_BAR_EMPTY); for(int i=filled;i<bar_w;i++) printf("%s",BAR_HALF);
    set_color(C_RESET); fflush(stdout);
}

/*
 * [MOD 2] Barra de score proporcional para o ranking
 * Compara o score de cada entrada com o score maximo (1o lugar)
 */
void draw_rank_bar(int x, int y, int bar_w, int sc, int max_sc) {
    if (max_sc<=0) max_sc=1;
    int filled=(sc*bar_w)/max_sc;
    if (filled>bar_w) filled=bar_w;
    if (filled<1&&sc>0) filled=1;
    gotoxy(x,y);
    set_color(C_RANK_BAR); for(int i=0;i<filled;i++) printf("%s",BAR_MED);
    set_color(C_BG);       for(int i=filled;i<bar_w;i++) printf("%s",BAR_HALF);
    set_color(C_RESET); fflush(stdout);
}

/* ========================= OBSTACULOS ========================= */

void spawn_obstacles(void) {
    obstacleCount=0;
    int mx=WIDTH/2, my=(TOP+HEIGHT)/2;
    for (int i=0;i<OBSTACLE_COUNT&&obstacleCount<OBSTACLE_COUNT;i++) {
        int x,y,ok,att=0;
        do {
            ok=1; x=rand()%WIDTH+1; y=rand()%(HEIGHT-TOP-1)+TOP+1;
            if(abs(x-mx)<=5&&abs(y-my)<=2){ok=0;continue;}
            if(is_on_snake(x,y)){ok=0;continue;}
            if(is_obstacle(x,y)){ok=0;continue;}
            att++; if(att>200) break;
        } while(!ok);
        if(att<=200){obstacles[obstacleCount].x=x;obstacles[obstacleCount].y=y;obstacleCount++;}
    }
}

void draw_obstacle(int x, int y) {
    int col=arena_col(x); gotoxy(col,y);
    set_color(C_OBSTACLE); printf("%s ",SYM_OBSTACLE); set_color(C_RESET); fflush(stdout);
}
void draw_all_obstacles(void) { for(int i=0;i<obstacleCount;i++) draw_obstacle(obstacles[i].x,obstacles[i].y); }

/* ========================= FUNDO DA ARENA ========================= */

void draw_board_border(void) {
    int bc=border_color_for_level(); set_color(bc);
    gotoxy(ARENA_LEFT,TOP); printf("%s",BOX_TL);
    for(int x=0;x<WIDTH*2;x++) printf("%s",BOX_H);
    printf("%s",BOX_TR);
    for(int y=TOP+1;y<HEIGHT;y++) { gotoxy(ARENA_LEFT,y); printf("%s",BLOCK); gotoxy(ARENA_RIGHT,y); printf("%s",BLOCK); }
    gotoxy(ARENA_LEFT,HEIGHT); printf("%s",BOX_BL);
    for(int x=0;x<WIDTH*2;x++) printf("%s",BOX_H);
    printf("%s",BOX_BR);
    set_color(C_RESET); fflush(stdout);
}

void draw_board_background(void) {
    for(int y=TOP+1;y<HEIGHT;y++) {
        gotoxy(ARENA_LEFT+1,y); set_color(C_BG);
        for(int x=0;x<WIDTH;x++) printf((x+y)%4==0?"%s ":  "  ", DOT_BG);
    }
    set_color(C_RESET); fflush(stdout);
}

/* ========================= BFS VISUALIZATION ========================= */

void draw_bfs_visited_overlay(void) {
    if(!showBfsVisit) return;
    for(int i=0;i<bfs_visited_count;i++) {
        int x=bfs_visited_cells[i].x, y=bfs_visited_cells[i].y;
        if(is_on_snake(x,y)||fruit_at(x,y)>=0||is_obstacle(x,y)||is_on_bfs_path(x,y)) continue;
        gotoxy(arena_col(x),y); set_color(C_BFS_VISIT); printf(". "); set_color(C_RESET);
    }
    fflush(stdout);
}

void draw_bfs_path_overlay(void) {
    if(!showBfsPath) return;
    for(int i=0;i<bfs_path_len;i++) {
        int x=bfs_path[i].x, y=bfs_path[i].y;
        if(is_on_snake(x,y)||fruit_at(x,y)>=0||is_obstacle(x,y)) continue;
        gotoxy(arena_col(x),y); set_color(C_BFS_PATH); printf("%s ",SYM_PATH); set_color(C_RESET);
    }
    fflush(stdout);
}

void clear_bfs_overlay(void) {
    for(int i=0;i<bfs_visited_count;i++) {
        int x=bfs_visited_cells[i].x, y=bfs_visited_cells[i].y;
        if(is_on_snake(x,y)||fruit_at(x,y)>=0||is_obstacle(x,y)) continue;
        int col=arena_col(x); gotoxy(col,y); set_color(C_BG);
        printf((x+y)%4==0?"%s ":"  ", DOT_BG);
    }
    set_color(C_RESET); fflush(stdout);
}

/* ========================= HUD LATERAL ========================= */

void draw_side_panel_frame(void) {
    int L=PANEL_X, R=PANEL_X+PANEL_W;
    draw_box_double(L,TOP,R,HEIGHT,C_PANEL);
    char title[48]; snprintf(title,sizeof(title),"%s SNAKE v5",SYM_BRAIN);
    print_centered_range(L,R,TOP+1,C_TITLE,title);
    draw_separator_double(L,TOP+2,R,C_PANEL);
    write_at(L+2,TOP+3, C_PANEL_HDR,"SCORE");
    write_at(L+2,TOP+5, C_PANEL_HDR,"NIVEL");
    write_at(L+2,TOP+7, C_PANEL_HDR,"SPEED");
    write_at(L+2,TOP+9, C_PANEL_HDR,"TEMPO");
    write_at(L+2,TOP+11,C_PANEL_HDR,"RECORDE");
    draw_separator_double(L,TOP+13,R,C_PANEL);
    write_at(L+2,TOP+14,C_PANEL_HDR,"MODO");
    draw_separator_double(L,TOP+16,R,C_PANEL);
    char bline[32]; snprintf(bline,sizeof(bline),"%s BFS INFO",SYM_BRAIN);
    write_at(L+2,TOP+17,C_PANEL_HDR,bline);
    draw_separator_double(L,TOP+21,R,C_PANEL);
    char cline[32]; snprintf(cline,sizeof(cline),"%s CONTROLES",SYM_CTRL);
    write_at(L+2,TOP+22,C_PANEL_HDR,cline);
}

const char *speed_icon(void) {
    if(speedMs>110) return SYM_SPEED_SLOW;
    if(speedMs>85)  return SYM_SPEED_MED;
    if(speedMs>65)  return SYM_SPEED_FAST;
    return SYM_SPEED_INS;
}
const char *speed_label(void) {
    if(speedMs>110) return "SLOW  ";
    if(speedMs>85)  return "NORMAL";
    if(speedMs>65)  return "FAST  ";
    return "INSANE";
}

void update_side_panel(void) {
    int L=PANEL_X; char buf[64];
    if(lastScore!=score) { snprintf(buf,sizeof(buf),"%06d",score); write_at(L+2,TOP+4,C_SCORE,buf); lastScore=score; }
    if(lastLevel!=level) {
        snprintf(buf,sizeof(buf),"%d  ",level); write_at(L+2,TOP+6,C_LEVEL,buf);
        int lb=(level-1)*LEVEL_STEP, ln=level*LEVEL_STEP, prog=score-lb, need=ln-lb;
        draw_progress_bar(L+2,TOP+7,PANEL_W-3,prog,need); lastLevel=level;
    } else {
        int lb=(level-1)*LEVEL_STEP, ln=level*LEVEL_STEP, prog=score-lb, need=ln-lb;
        if(need>0) draw_progress_bar(L+2,TOP+7,PANEL_W-3,prog,need);
    }
    snprintf(buf,sizeof(buf),"%s %s",speed_icon(),speed_label()); write_at(L+2,TOP+8,C_SPEED,buf);
    int elapsed=(int)(time(NULL)-startTime)-pausedSeconds;
    if(paused) elapsed=(int)(pauseStart-startTime)-pausedSeconds;
    if(elapsed<0) elapsed=0;
    if(elapsed!=lastElapsed) {
        snprintf(buf,sizeof(buf),"%02d:%02d",elapsed/60,elapsed%60);
        write_at(L+2,TOP+10,C_TIME,buf); lastElapsed=elapsed;
    }
    int rec=best_score(); snprintf(buf,sizeof(buf),"%06d",rec);
    write_at(L+2,TOP+12,(score>0&&score>=rec)?C_BEST:C_PANEL_VAL,buf);
    if(score>0&&score>=rec) write_at(L+10,TOP+12,C_BEST,SYM_CROWN);
    else fill_spaces(L+10,TOP+12,4);
    if(autoMode) { snprintf(buf,sizeof(buf),"%s AUTO  ",SYM_ROBOT); write_at(L+2,TOP+15,C_MODE_AUTO,buf); }
    else         { snprintf(buf,sizeof(buf),"%s MANUAL",SYM_CTRL);  write_at(L+2,TOP+15,C_MODE_MAN,buf); }
    snprintf(buf,sizeof(buf),"Path: %3d   ",bfs_path_len);   write_at(L+2,TOP+18,C_BFS_INFO,buf);
    snprintf(buf,sizeof(buf),"Visit:%3d   ",bfs_visited_count); write_at(L+2,TOP+19,C_BFS_INFO,buf);
    snprintf(buf,sizeof(buf),"Frutas:%d   ",fruitsEaten);   write_at(L+2,TOP+20,C_PANEL_VAL,buf);
    if(autoMode) write_at(L+2,TOP+23,C_NORMAL,"T  Manual       ");
    else         write_at(L+2,TOP+23,C_NORMAL,"WASD Mover      ");
    write_at(L+2,TOP+24,C_NORMAL,"V  Caminho BFS  ");
    write_at(L+2,TOP+25,C_NORMAL,"G  Visitados    ");
    write_at(L+2,TOP+26,C_NORMAL,"T  Modo Auto    ");
    write_at(L+2,TOP+27,C_NORMAL,"P  Pausar       ");
    if(lastCombo!=comboCount) {
        if(comboCount>=3) { snprintf(buf,sizeof(buf),"%s x%d COMBO! ",SYM_FIRE,comboCount); write_at(L+2,TOP+28,C_COMBO,buf); }
        else fill_spaces(L+2,TOP+28,PANEL_W-3);
        lastCombo=comboCount;
    }
    if(paused) { snprintf(buf,sizeof(buf),"%s PAUSADO",SYM_PAUSE); write_at(L+2,TOP+29,C_PAUSED,buf); }
    else fill_spaces(L+2,TOP+29,12);

    /* [MOD 5] Indicador de tempo ate proxima mudanca de fruta */
    if(level>=5) {
        int elapsed_fruit=(int)(time(NULL)-fruit_move_timer);
        int remaining=FRUIT_MOVE_INTERVAL-elapsed_fruit;
        if(remaining<0) remaining=0;
        snprintf(buf,sizeof(buf),"Frutas:%ds  ",remaining);
        write_at(L+2,TOP+30,12,buf);
    } else {
        fill_spaces(L+2,TOP+30,PANEL_W-3);
    }
}

/* ========================= COBRA ========================= */

/*
 * [MOD 3] draw_head: usa Pac-Man como simbolo
 * [MOD 4] Aplica a cor do nivel via snake_color_for_level()
 *
 * pacman_frame alterna entre 0 e 1 a cada update:
 *   frame 0 -> "C" (boca aberta)  = cor normal
 *   frame 1 -> "O" (boca fechada) = cor mais clara (fundo branco + texto)
 *
 * Como o console tem limitacao de emojis para Pac-Man exato,
 * usamos o circulo amarelo e alternamos o FUNDO para simular boca
 */
void draw_head(int x, int y) {
    gotoxy(arena_col(x), y);
    if (autoMode) {
        /* Modo auto: robo */
        set_color(snake_color_for_level());
        printf("%s", SYM_HEAD_AUTO);
    } else {
        /*
         * [MOD 3] Pac-Man: alternamos entre duas representacoes
         * frame par  -> C (boca aberta) - mais brilhante
         * frame impar-> O (boca fechada) - normal
         * Usamos cor de fundo para criar o efeito visual
         */
        if (pacman_frame % 2 == 0) {
            /* Boca "aberta": fundo escuro + simbolo amarelo brilhante */
            set_color(0x0E); /* amarelo brilhante sobre preto */
            printf("C ");   /* 'C' simula Pac-Man de boca aberta */
        } else {
            /* Boca "fechada": circulo completo */
            set_color(0xE0); /* fundo amarelo + texto preto */
            printf("O ");   /* 'O' simula Pac-Man fechado */
        }
    }
    set_color(C_RESET);
    fflush(stdout);
}

/*
 * [MOD 4] draw_body: usa cor do nivel
 */
void draw_body(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(snake_color_for_level()); /* [MOD 4] */
    printf("%s ", speedMs<=65 ? SYM_BODY_FAST : SYM_BODY);
    set_color(C_RESET);
    fflush(stdout);
}

/*
 * [MOD 4] draw_tail_seg: usa cor do nivel
 */
void draw_tail_seg(int x, int y) {
    gotoxy(arena_col(x), y);
    set_color(snake_color_for_level()); /* [MOD 4] */
    printf("%s ", SYM_TAIL);
    set_color(C_RESET);
    fflush(stdout);
}

void erase_cell(int x, int y) {
    int col=arena_col(x); gotoxy(col,y); set_color(C_BG);
    printf((x+y)%4==0?"%s ":"  ", DOT_BG);
    set_color(C_RESET); fflush(stdout);
}

/* ========================= PARTICULAS (MOD 6) ========================= */

/*
 * [MOD 6] spawn_particle: cria uma particula na posicao dada
 * As particulas ficam vivas por PARTICLE_LIFE frames, depois somem
 * Sao desenhadas como pontos/bullets com a cor do nivel
 */
#define PARTICLE_LIFE 4

void spawn_particle(int x, int y) {
    /* Nao criar particulas em posicoes invalidas */
    if (x<1||x>WIDTH||y<=TOP||y>=HEIGHT) return;
    /* Encontra slot vazio ou o mais antigo */
    int slot = 0;
    for (int i=0;i<MAX_PARTICLES;i++) {
        if (particles[i].life<=0) { slot=i; break; }
        if (particles[i].life < particles[slot].life) slot=i;
    }
    particles[slot].x    = x;
    particles[slot].y    = y;
    particles[slot].life = PARTICLE_LIFE;
    particles[slot].color = snake_color_for_level();
    /* Alterna simbolo para variedade visual */
    particles[slot].sym  = (particleCount%2==0) ? SYM_PART_1 : SYM_PART_2;
    if (particleCount < MAX_PARTICLES) particleCount++;
}

/*
 * [MOD 6] update_particles: decrementa vida e apaga as que morreram
 * Chamada a cada frame de update_game
 */
void update_particles(void) {
    for (int i=0;i<MAX_PARTICLES;i++) {
        if (particles[i].life<=0) continue;
        particles[i].life--;
        if (particles[i].life<=0) {
            /* Particula morreu: apaga da tela se nao tem nada sobre ela */
            int px=particles[i].x, py=particles[i].y;
            if (!is_on_snake(px,py)&&fruit_at(px,py)<0&&!is_obstacle(px,py))
                erase_cell(px,py);
        } else {
            /* Ainda viva: redesenha com cor mais fraca conforme envelhece */
            if (!is_on_snake(particles[i].x,particles[i].y)&&
                fruit_at(particles[i].x,particles[i].y)<0&&
                !is_obstacle(particles[i].x,particles[i].y)) {
                int col=particles[i].life>2 ? particles[i].color : C_BG+1;
                gotoxy(arena_col(particles[i].x), particles[i].y);
                set_color(col);
                printf("%s ", particles[i].sym);
                set_color(C_RESET);
            }
        }
    }
    fflush(stdout);
}

/* ========================= FRUTAS ========================= */

void draw_fruit(int i) {
    int col=arena_col(fruits[i].x); gotoxy(col,fruits[i].y);
    set_color(fruits[i].color); printf("%s",fruits[i].symbol);
    set_color(C_RESET); fflush(stdout);
}

static const struct { int value; const char *symbol; int color; int rarity; } FRUIT_TABLE[] = {
    { 10, SYM_APPLE,  13, 0 },
    { 20, SYM_GRAPE,  13, 0 },
    { 30, SYM_CHERRY, 12, 0 },
    { 50, SYM_STAR,   14, 1 },
    { 80, SYM_GEM,    11, 2 },
};
#define FRUIT_TABLE_LEN 5

void spawn_fruit_anim(int i) {
    int col=arena_col(fruits[i].x), y=fruits[i].y;
    for(int f=0;f<2;f++) { gotoxy(col,y); set_color(C_FLASH); printf("* "); fflush(stdout); Sleep(40); erase_cell(fruits[i].x,y); Sleep(30); }
    draw_fruit(i);
}

void spawn_fruit(int i) {
    int x,y,ok;
    do {
        ok=1; x=rand()%WIDTH+1; y=rand()%(HEIGHT-TOP-1)+TOP+1;
        if(is_on_snake(x,y)){ok=0;continue;} if(is_obstacle(x,y)){ok=0;continue;}
        for(int j=0;j<FRUIT_COUNT;j++) if(j!=i&&fruits[j].x==x&&fruits[j].y==y){ok=0;break;}
    } while(!ok);
    int roll=rand()%100, fi;
    if(roll<10) fi=4; else if(roll<40) fi=3; else fi=rand()%3;
    fruits[i].x=x; fruits[i].y=y; fruits[i].value=FRUIT_TABLE[fi].value;
    fruits[i].symbol=FRUIT_TABLE[fi].symbol; fruits[i].color=FRUIT_TABLE[fi].color;
    fruits[i].rarity=FRUIT_TABLE[fi].rarity;
    spawn_fruit_anim(i);
}

/*
 * [MOD 5] move_all_fruits: reposiciona todas as frutas simultaneamente
 * Ativada automaticamente a cada FRUIT_MOVE_INTERVAL segundos quando level >= 5
 * Animacao rapida de "flash" em cada fruta antes de mover
 */
void move_all_fruits(void) {
    /* Apaga todas as frutas com flash de saida */
    for (int i=0;i<FRUIT_COUNT;i++) {
        gotoxy(arena_col(fruits[i].x), fruits[i].y);
        set_color(14); printf("* "); fflush(stdout);
        Sleep(30);
        erase_cell(fruits[i].x, fruits[i].y);
    }

    /* Gera novas posicoes mantendo o tipo de cada fruta */
    for (int i=0;i<FRUIT_COUNT;i++) {
        int x,y,ok,att=0;
        do {
            ok=1; x=rand()%WIDTH+1; y=rand()%(HEIGHT-TOP-1)+TOP+1;
            if(is_on_snake(x,y)){ok=0;continue;}
            if(is_obstacle(x,y)){ok=0;continue;}
            for(int j=0;j<i;j++) if(fruits[j].x==x&&fruits[j].y==y){ok=0;break;}
            att++; if(att>300) break;
        } while(!ok);
        fruits[i].x=x; fruits[i].y=y;
        draw_fruit(i);
    }

    /* Recalcula BFS com novas posicoes */
    find_nearest_fruit_bfs();
    draw_bfs_visited_overlay();
    draw_bfs_path_overlay();
}

/* ========================= EFEITOS ========================= */

void flash_eat(int rarity) {
    int flashes=rarity+1, fc=(rarity==2)?11:(rarity==1?14:10), bc=border_color_for_level();
    for(int f=0;f<flashes;f++) { draw_box_unicode(ARENA_LEFT,TOP,ARENA_RIGHT,HEIGHT,fc); Sleep(25); draw_box_unicode(ARENA_LEFT,TOP,ARENA_RIGHT,HEIGHT,bc); Sleep(25); }
    draw_board_border();
}

void anim_death(void) {
    int cx=ARENA_LEFT+WIDTH, cy=(TOP+HEIGHT)/2;
    char msg[32]; snprintf(msg,sizeof(msg)," %s GAME OVER %s ",SYM_SKULL,SYM_SKULL);
    for(int i=0;i<4;i++) {
        draw_box_unicode(ARENA_LEFT,TOP,ARENA_RIGHT,HEIGHT,C_GAMEOVER);
        if(i%2==0) write_at(cx-(int)strlen(msg)/2,cy,C_GAMEOVER,msg);
        else fill_spaces(cx-(int)strlen(msg)/2,cy,(int)strlen(msg));
        Sleep(150);
    }
    draw_board_border();
}

void anim_level_up(void) {
    char msg[32]; int cx=ARENA_LEFT+WIDTH, cy=(TOP+HEIGHT)/2;
    snprintf(msg,sizeof(msg),"  LEVEL %d!  ",level);
    for(int i=0;i<3;i++) { write_at(cx-(int)strlen(msg)/2,cy,C_FLASH,msg); Sleep(120); fill_spaces(cx-(int)strlen(msg)/2,cy,(int)strlen(msg)); Sleep(80); }
    for(int x=1;x<=WIDTH;x++) erase_cell(x,cy);
    for(int i=0;i<FRUIT_COUNT;i++) if(fruits[i].y==cy) draw_fruit(i);
    for(int i=0;i<obstacleCount;i++) if(obstacles[i].y==cy) draw_obstacle(obstacles[i].x,obstacles[i].y);
    for(int i=snakeLen-1;i>=0;i--) { if(snake[i].y!=cy) continue; if(i==0) draw_head(snake[i].x,snake[i].y); else draw_body(snake[i].x,snake[i].y); }
    draw_board_border();
}

/* ========================= OVERLAY DE PAUSA ========================= */

void draw_pause_overlay(void) {
    int arenaW=WIDTH*2, boxW=20;
    int L=ARENA_LEFT+1+(arenaW-boxW)/2, R=L+boxW, T=(TOP+HEIGHT)/2-2, B=T+4;
    draw_box_double(L,T,R,B,C_PAUSED); clear_inside_box(L,T,R,B);
    char pt[32]; snprintf(pt,sizeof(pt),"%s PAUSADO",SYM_PAUSE);
    print_centered_range(L,R,T+1,C_PAUSED,pt);
    print_centered_range(L,R,T+2,C_NORMAL,"P para retomar");
}

void clear_pause_overlay(void) {
    int arenaW=WIDTH*2, boxW=20;
    int L=ARENA_LEFT+1+(arenaW-boxW)/2, R=L+boxW, T=(TOP+HEIGHT)/2-2, B=T+4;
    for(int y=T;y<=B;y++) { gotoxy(L,y); for(int x=L;x<=R+1;x++) putchar(' '); } fflush(stdout);
    draw_board_border();
    for(int y=T;y<=B;y++) for(int lx=1;lx<=WIDTH;lx++) { int col=arena_col(lx); if(col>=L&&col<=R+1) erase_cell(lx,y); }
    draw_all_obstacles();
    for(int i=0;i<FRUIT_COUNT;i++) draw_fruit(i);
    for(int i=snakeLen-1;i>=0;i--) { if(i==0) draw_head(snake[i].x,snake[i].y); else draw_body(snake[i].x,snake[i].y); }
    draw_bfs_visited_overlay(); draw_bfs_path_overlay();
}

/* ========================= INIT JOGO ========================= */

void init_game(void) {
    snakeLen=5; score=0; level=1; speedMs=INITIAL_SPEED;
    paused=0; gameOver=0; pausedSeconds=0;
    lastElapsed=-1; lastLevel=-1; lastScore=-1; lastFruits=-1; lastCombo=-1;
    fruitsEaten=0; comboCount=0; bfs_path_len=0; bfs_visited_count=0;
    pacman_frame=0; /* [MOD 3] */
    particleCount=0; /* [MOD 6] */
    memset(particles,0,sizeof(particles)); /* [MOD 6] */
    fruit_move_timer=time(NULL); /* [MOD 5] */

    int mx=WIDTH/2, my=(TOP+HEIGHT)/2;
    for(int i=0;i<snakeLen;i++) { snake[i].x=mx-i; snake[i].y=my; }
    dir=DIR_RIGHT; nextDir=DIR_RIGHT;

    clear_screen();
    spawn_obstacles();
    draw_board_border(); draw_board_background(); draw_all_obstacles();
    draw_side_panel_frame();
    for(int i=snakeLen-1;i>=0;i--) {
        if(i==0) draw_head(snake[i].x,snake[i].y);
        else if(i==snakeLen-1) draw_tail_seg(snake[i].x,snake[i].y);
        else draw_body(snake[i].x,snake[i].y);
    }
    for(int i=0;i<FRUIT_COUNT;i++) spawn_fruit(i);
    find_nearest_fruit_bfs(); draw_bfs_visited_overlay(); draw_bfs_path_overlay();
    startTime=time(NULL); update_side_panel();
}

/* ========================= UPDATE ========================= */

void update_game(void) {
    if(paused||gameOver) return;
    clear_bfs_overlay();

    /* [MOD 3] Incrementa frame do Pac-Man para animar a boca */
    pacman_frame++;

    if(autoMode) {
        find_nearest_fruit_bfs();
        if(bfs_path_len>0) {
            int nx=bfs_path[0].x, ny=bfs_path[0].y, hx=snake[0].x, hy=snake[0].y;
            int ddx=nx-hx, ddy=ny-hy;
            if(ddy==-1) nextDir=DIR_UP; else if(ddx==1) nextDir=DIR_RIGHT;
            else if(ddy==1) nextDir=DIR_DOWN; else if(ddx==-1) nextDir=DIR_LEFT;
        }
    }

    dir=nextDir;
    int nx=snake[0].x, ny=snake[0].y;
    if(dir==DIR_UP) ny--; else if(dir==DIR_RIGHT) nx++;
    else if(dir==DIR_DOWN) ny++; else if(dir==DIR_LEFT) nx--;

    if(nx<1||nx>WIDTH||ny<=TOP||ny>=HEIGHT) { gameOver=1; return; }
    if(is_obstacle(nx,ny)) { gameOver=1; return; }

    int fruitIndex=fruit_at(nx,ny);
    if(fruitIndex==-1) {
        for(int i=0;i<snakeLen-1;i++) if(snake[i].x==nx&&snake[i].y==ny){gameOver=1;return;}
    } else {
        for(int i=0;i<snakeLen;i++) if(snake[i].x==nx&&snake[i].y==ny){gameOver=1;return;}
    }

    /* [MOD 6] Cria particula na posicao do penultimo segmento (rastro) */
    if (snakeLen > 2) {
        spawn_particle(snake[snakeLen-1].x, snake[snakeLen-1].y);
    }

    draw_body(snake[0].x,snake[0].y);
    Segment oldTail=snake[snakeLen-1];
    for(int i=snakeLen;i>0;i--) snake[i]=snake[i-1];
    snake[0].x=nx; snake[0].y=ny;

    if(fruitIndex!=-1) {
        int rarity=fruits[fruitIndex].rarity;
        score+=fruits[fruitIndex].value; snakeLen++;
        if(snakeLen>=MAX_SNAKE) snakeLen=MAX_SNAKE-1;
        fruitsEaten++; comboCount++;
        int newLevel=score/LEVEL_STEP+1, didLevel=(newLevel>level);
        if(didLevel) { level=newLevel; speedMs-=8; if(speedMs<MIN_SPEED) speedMs=MIN_SPEED; fruit_move_timer=time(NULL); }
        spawn_fruit(fruitIndex);
        draw_tail_seg(snake[snakeLen-1].x,snake[snakeLen-1].y);
        draw_head(nx,ny);
        find_nearest_fruit_bfs(); draw_bfs_visited_overlay(); draw_bfs_path_overlay();
        update_side_panel(); flash_eat(rarity);
        if(didLevel) { anim_level_up(); draw_board_border(); }
    } else {
        erase_cell(oldTail.x,oldTail.y);
        draw_tail_seg(snake[snakeLen-1].x,snake[snakeLen-1].y);
        draw_head(nx,ny);
        find_nearest_fruit_bfs(); draw_bfs_visited_overlay(); draw_bfs_path_overlay();
        int el=(int)(time(NULL)-startTime)-pausedSeconds;
        if(el!=lastElapsed||lastScore!=score) update_side_panel();
    }

    /* [MOD 6] Atualiza particulas (fade/morte) */
    update_particles();

    /*
     * [MOD 5] Verifica se deve mover frutas
     * Condicao: level >= 5 E passaram FRUIT_MOVE_INTERVAL segundos
     */
    if(level>=5&&!paused) {
        time_t now=time(NULL);
        if((int)(now-fruit_move_timer)>=FRUIT_MOVE_INTERVAL) {
            move_all_fruits();
            fruit_move_timer=now;
        }
    }
}

/* ================================================================
 * [MOD 1] MENU PRINCIPAL SOFISTICADO
 *
 * Design: tema neon/cyber com fundo de grade decorativa
 * Estrutura:
 *   - Grade de pontos animada no fundo
 *   - Arte ASCII grande com gradiente de cores por linha
 *   - Badge de versao no canto
 *   - Separadores com ornamentos nos cantos
 *   - High score com coroa animada
 *   - Itens do menu com indicadores << >> coloridos por opcao
 * ================================================================ */

/* Arte ASCII da palavra SNAKE - estilo blocado moderno */
static const char *TITLE_ART[] = {
    " ##### #   # ##### #   # ##### ",
    " #     ##  # #   # #  #  #     ",
    " ##### # # # ##### ####  ####  ",
    "     # #  ## #   # #  #  #     ",
    " ##### #   # #   # #   # ##### ",
};
#define TITLE_LINES 5

/* Gradiente de cores por linha da arte (efeito de cor) */
static int TITLE_COLORS[] = { 14, 11, 10, 9, 13 };

static void draw_menu_background(int L, int T, int R, int B) {
    /*
     * [MOD 1] Fundo de grade decorativa com pontos
     * Cria sensacao de profundidade e sofisticacao
     * Usa padroes diferentes para cantos, bordas e interior
     */
    set_color(C_MENU_DIM);
    for (int y=T+1;y<B;y++) {
        for (int x=L+1;x<R;x++) {
            gotoxy(x, y);
            /* Grid de 4x2: pontos nos cruzamentos */
            if (x%4==0 && y%2==0) printf("+");
            else if (x%4==0) printf(":");
            else if (y%2==0) printf("-");
            else printf(" ");
        }
    }
    set_color(C_RESET);
    fflush(stdout);
}

static void draw_menu_frame(int L, int T, int R, int B) {
    /*
     * [MOD 1] Moldura dupla com ornamentos nos cantos
     * Usa caracteres box-drawing especiais para visual premium
     */
    /* Moldura externa - ciano */
    set_color(C_MENU_FRAME);
    gotoxy(L, T); printf("%s",BOX_TLH);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    printf("%s",BOX_TRH);
    gotoxy(L, B); printf("%s",BOX_BLH);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    printf("%s",BOX_BRH);
    for(int y=T+1;y<B;y++) { gotoxy(L,y); printf("%s",BOX_DV); gotoxy(R,y); printf("%s",BOX_DV); }

    /* Ornamentos nos cantos internos (+2 de offset) */
    set_color(C_MENU_INNER);
    gotoxy(L+2, T+1); printf("*");
    gotoxy(R-2, T+1); printf("*");
    gotoxy(L+2, B-1); printf("*");
    gotoxy(R-2, B-1); printf("*");

    set_color(C_RESET);
    fflush(stdout);
}

static void draw_menu_separator(int L, int y, int R, int color) {
    /* [MOD 1] Separador com tracejado e ornamentos laterais */
    set_color(color);
    gotoxy(L+1, y); printf("|");
    for(int x=L+2;x<R-1;x++) printf(x%2==0?"=":"-");
    printf("|");
    set_color(C_RESET);
    fflush(stdout);
}

void render_menu_screen(void) {
    if (menuNeedsRedraw) {
        clear_screen();

        /* [MOD 1] Layout centrado na tela de 80 colunas */
        int L=5, R=74, T=0, B=31;
        int cx=(L+R)/2;

        /* Fundo decorativo */
        draw_menu_background(L, T, R, B);

        /* Moldura principal */
        draw_menu_frame(L, T, R, B);

        /* Limpa area interna para o conteudo */
        for(int y=T+1;y<B;y++) {
            for(int x=L+1;x<R;x++) { gotoxy(x,y); printf(" "); }
        }
        fflush(stdout);

        /* === BADGE DE VERSAO - canto superior direito === */
        set_color(C_MENU_DIM);
        gotoxy(R-10, T+1); printf("v 5 . 0");
        set_color(C_RESET); fflush(stdout);

        /* === ARTE ASCII - titulo grande === */
        /* [MOD 1] Cada linha tem cor diferente para efeito de gradiente */
        int ty = T+3;
        for(int r=0;r<TITLE_LINES;r++) {
            int len=(int)strlen(TITLE_ART[r]);
            int tx=cx-len/2;
            gotoxy(tx, ty+r);
            set_color(TITLE_COLORS[r]);
            printf("%s", TITLE_ART[r]);
        }
        set_color(C_RESET); fflush(stdout);

        /* === SUBTITULO === */
        char sub[80];
        snprintf(sub,sizeof(sub),"[ B F S  E D I T I O N  -  I N T E L L I G E N T  S N A K E ]");
        {
            int len=(int)strlen(sub), x=cx-len/2;
            gotoxy(x,T+9); set_color(C_MENU_VERS); printf("%s",sub); set_color(C_RESET); fflush(stdout);
        }

        /* Linha decorativa abaixo do titulo */
        draw_menu_separator(L, T+10, R, C_MENU_ACCENT);

        /* === INSTRUCOES DE NAVEGACAO === */
        {
            char nav[]="  W/S ou SETAS : NAVEGAR    ENTER : SELECIONAR    ESC : SAIR  ";
            int len=(int)strlen(nav), x=cx-len/2;
            gotoxy(x,T+11); set_color(C_MENU_DIM); printf("%s",nav); set_color(C_RESET); fflush(stdout);
        }

        /* Separador antes do menu */
        draw_menu_separator(L, T+12, R, C_MENU_FRAME);

        /* Separador do rodape */
        draw_menu_separator(L, B-3, R, C_MENU_FRAME);

        /* === RODAPE com creditos === */
        {
            char cred[]="BFS + Grafos Implicitos + Estruturas de Dados  |  2025";
            int len=(int)strlen(cred), x=cx-len/2;
            gotoxy(x,B-2); set_color(C_MENU_DIM); printf("%s",cred); set_color(C_RESET); fflush(stdout);
        }

        menuNeedsRedraw=0;
        menuLastIndex=-1;
    }

    /* === CURSOR PISCANTE === */
    {
        int L=5, R=74, T=0;
        int cx=(L+R)/2;
        for(int i=0;i<4;i++) {
            static DWORD last=0; static int on=1;
            DWORD now=GetTickCount(); if(now-last>450){on=!on;last=now;}
            gotoxy(cx-18, T+14+i*3);
            if(i==menuIndex&&on){set_color(14);printf(">");}
            else{set_color(0);printf(" ");}
            set_color(C_RESET); fflush(stdout);
        }
    }

    /* === ITENS DO MENU === */
    if (menuLastIndex != menuIndex) {
        int L=5, R=74, T=0;
        int cx=(L+R)/2;

        /* [MOD 1] Cada opcao tem cor e icone proprios */
        const char *labels[] = {
            "  JOGAR  MANUAL  ",
            "  JOGAR  AUTO (BFS)  ",
            "  HALL OF FAME  ",
            "  SAIR  "
        };
        int hiCol[]  = { 10, 9, 14, 12 };     /* cores selecionado */
        int normCol[]= { 7,  7,  7,  8  };    /* cores normal      */

        for(int i=0;i<4;i++) {
            int oy=T+14+i*3;
            /* Limpa a linha */
            gotoxy(L+1,oy); for(int x=L+1;x<R;x++) putchar(' ');

            if(i==menuIndex) {
                /* Item selecionado: indicadores << >> + cor brilhante + fundo */
                char line[60];
                snprintf(line,sizeof(line),"[%s]",labels[i]);
                /* Indicadores laterais */
                gotoxy(L+3,oy); set_color(hiCol[i]); printf("<<");
                gotoxy(R-4,oy); set_color(hiCol[i]); printf(">>");
                /* Texto centralizado */
                int len=(int)strlen(line), x=cx-len/2;
                gotoxy(x,oy); set_color(hiCol[i]); printf("%s",line);
                /* Sublinha do item selecionado */
                gotoxy(L+4,oy+1); set_color(hiCol[i]);
                for(int x2=L+4;x2<R-4;x2++) printf("_");
                set_color(C_RESET); fflush(stdout);
            } else {
                /* Item normal: texto simples centralizado */
                int len=(int)strlen(labels[i]), x=cx-len/2;
                gotoxy(x,oy); set_color(normCol[i]); printf("%s",labels[i]);
                /* Limpa sublinha */
                gotoxy(L+4,oy+1); for(int x2=L+4;x2<R-4;x2++) putchar(' ');
                set_color(C_RESET); fflush(stdout);
            }
        }

        /* === HIGH SCORE com coroa === */
        {
            int rs=best_score();
            int L=5, R=74, T=0, B=31, cx=(L+R)/2;
            /* Limpa area */
            gotoxy(L+1,B-2); for(int x=L+1;x<R;x++) putchar(' ');

            if(rs>0) {
                char rec[60];
                snprintf(rec,sizeof(rec),"%s  RECORD MUNDIAL :  %06d  %s",SYM_CROWN,rs,SYM_CROWN);
                int len=(int)strlen(rec), x=cx-len/2;
                gotoxy(x,B-2); set_color(14); printf("%s",rec);
            } else {
                char rec[]="- - -  SEM RECORD AINDA  - - -";
                int len=(int)strlen(rec), x=cx-len/2;
                gotoxy(x,B-2); set_color(8); printf("%s",rec);
            }
            set_color(C_RESET); fflush(stdout);
        }

        menuLastIndex=menuIndex;
    }
}

/* ================================================================
 * [MOD 2] TELA DE RANKING POS-PARTIDA
 *
 * Exibida IMEDIATAMENTE apos digitar o nome, antes do game over
 * Layout:
 *   - Cabecalho com titulo e pontuacao da partida atual
 *   - Top 10 com medalhas, nomes, scores e barras proporcionais
 *   - Posicao do jogador atual em destaque (fundo ciano)
 *   - Rodape com instrucoes para continuar
 * ================================================================ */

void render_postrank_screen(void) {
    if (!postrankNeedsRedraw) return;

    clear_screen();

    /* Layout: caixa grande centralizada */
    int L=4, R=75, T=0, B=32;
    int cx=(L+R)/2;

    /* === MOLDURA DUPLA === */
    set_color(11); /* ciano claro */
    gotoxy(L,T); printf("%s",BOX_TLH);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    printf("%s",BOX_TRH);
    gotoxy(L,B); printf("%s",BOX_BLH);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    printf("%s",BOX_BRH);
    for(int y=T+1;y<B;y++) { gotoxy(L,y); printf("%s",BOX_DV); gotoxy(R,y); printf("%s",BOX_DV); }
    set_color(C_RESET); fflush(stdout);

    /* Limpa interior */
    for(int y=T+1;y<B;y++) { gotoxy(L+1,y); for(int x=L+1;x<R;x++) putchar(' '); }
    fflush(stdout);

    /* === TITULO === */
    {
        char t1[]="H A L L   O F   F A M E";
        int len=(int)strlen(t1), x=cx-len/2;
        gotoxy(x,T+1); set_color(14); printf("%s",t1); set_color(C_RESET); fflush(stdout);
    }

    /* Separador */
    set_color(11); gotoxy(L+1,T+2);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    set_color(C_RESET); fflush(stdout);

    /* === PONTUACAO DA PARTIDA ATUAL === */
    {
        char t2[80];
        snprintf(t2,sizeof(t2),"Sua partida:  %s  %06d pts  |  Nivel %d  |  Frutas: %d",
                 current_player_name, score, level, fruitsEaten);
        int len=(int)strlen(t2), x=cx-len/2;
        gotoxy(x,T+3); set_color(11); printf("%s",t2); set_color(C_RESET); fflush(stdout);
    }

    /* Separador */
    set_color(8); gotoxy(L+1,T+4);
    for(int x=L+1;x<R;x++) printf("-");
    set_color(C_RESET); fflush(stdout);

    /* === CABECALHO DAS COLUNAS === */
    {
        gotoxy(L+2,T+5); set_color(8);
        printf("  #    NOME                  SCORE     BARRA DE PONTOS");
        set_color(C_RESET); fflush(stdout);
    }

    set_color(8); gotoxy(L+1,T+6);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    set_color(C_RESET); fflush(stdout);

    /* === ENTRADAS DO RANKING === */
    int count=0;
    load_ranking(&count);

    /*
     * Descobre qual posicao pertence ao jogador atual
     * Compara nome E score para identificar a entrada correta
     */
    int player_rank = -1;
    for (int i=0;i<count;i++) {
        if (strcmp(ranking[i].name, current_player_name)==0 && ranking[i].score==score) {
            player_rank=i; break;
        }
    }

    /* Score maximo (1o lugar) para calcular barras proporcionais */
    int max_sc = (count>0) ? ranking[0].score : 1;
    if (max_sc < 1) max_sc = 1;

    /* Medalhas para top 3 */
    const char *medals[] = { SYM_MEDAL_GOLD, SYM_MEDAL_SILV, SYM_MEDAL_BRNZ };

    for (int i=0;i<10;i++) {
        int oy = T+7+i*2;  /* 2 linhas por entrada: score + barra */

        if (i < count) {
            /* === Linha de score === */
            int is_player = (i == player_rank);

            if (is_player) {
                /*
                 * [MOD 2] Jogador atual: destaque com fundo ciano
                 * Usa atributo de cor com fundo: 0x30 = fundo ciano, texto preto
                 */
                gotoxy(L+2, oy);
                set_color(0x30); /* fundo ciano + texto preto */
                printf("  >");
            } else {
                gotoxy(L+2, oy); set_color(C_RESET); printf("   ");
            }

            /* Medalha ou numero */
            if (i<3) {
                gotoxy(L+5, oy);
                set_color(i==0?C_RANK_GOLD:(i==1?C_RANK_SILV:C_RANK_BRNZ));
                printf("%s", medals[i]);
            } else {
                gotoxy(L+5, oy);
                set_color(C_RANK_NORMAL);
                printf("%2d", i+1);
            }

            /* Nome */
            gotoxy(L+8, oy);
            int nc = is_player ? C_RANK_PLAYER :
                     (i==0?C_RANK_GOLD:(i==1?C_RANK_SILV:(i==2?C_RANK_BRNZ:C_RANK_NORMAL)));
            set_color(nc);
            printf("%-20s", ranking[i].name);

            /* Score */
            set_color(is_player ? 15 : (i<3 ? nc : C_PANEL_VAL));
            printf("%06d", ranking[i].score);

            set_color(C_RESET);

            /* === Linha da barra proporcional === */
            draw_rank_bar(L+8, oy+1, 40, ranking[i].score, max_sc);

        } else {
            /* Linha vazia - posicao sem entrada */
            gotoxy(L+2, oy);
            set_color(C_BG);
            printf("   %2d  %-20s  ------", i+1, "---");
            set_color(C_RESET);
        }
        fflush(stdout);
    }

    /* === SEPARADOR + RODAPE === */
    set_color(11); gotoxy(L+1,B-2);
    for(int x=L+1;x<R;x++) printf("%s",BOX_DH);
    set_color(C_RESET); fflush(stdout);

    {
        char foot[]="Pressione ENTER ou qualquer tecla para continuar...";
        int len=(int)strlen(foot), x=cx-len/2;
        gotoxy(x,B-1); set_color(8); printf("%s",foot); set_color(C_RESET); fflush(stdout);
    }

    postrankNeedsRedraw=0;
}

/* ========================= RANKING DO MENU ========================= */

void render_ranking_screen(void) {
    if (!rankingNeedsRedraw) return;
    clear_screen();

    int L=8, R=71, T=1, B=30;
    int cx=(L+R)/2;

    draw_box_double(L,T,R,B,14);
    for(int y=T+1;y<B;y++) { gotoxy(L+1,y); for(int x=L+1;x<R;x++) putchar(' '); } fflush(stdout);

    {
        char t[]="HALL OF FAME  -  TOP 10";
        int len=(int)strlen(t), x=cx-len/2;
        gotoxy(x,T+1); set_color(14); printf("%s",t); set_color(C_RESET); fflush(stdout);
    }
    draw_separator_double(L,T+2,R,14);
    {
        char h[]="#    NOME                  SCORE";
        int len=(int)strlen(h), x=cx-len/2;
        gotoxy(x,T+3); set_color(8); printf("%s",h); set_color(C_RESET); fflush(stdout);
    }
    draw_separator_double(L,T+4,R,8);

    int count=0; load_ranking(&count);
    if(count==0) {
        char e[]="- - -  SEM SCORES  - - -";
        int len=(int)strlen(e), x=cx-len/2;
        gotoxy(x,T+13); set_color(8); printf("%s",e); set_color(C_RESET); fflush(stdout);
    } else {
        const char *medals[]={"1ST","2ND","3RD","4TH","5TH","6TH","7TH","8TH","9TH","10T"};
        int posCol[]={14,15,12,7,7,7,7,7,7,7};
        int max_sc = ranking[0].score; if(max_sc<1) max_sc=1;
        for(int i=0;i<count&&i<10;i++) {
            int oy=T+5+i*2;
            char line[80];
            snprintf(line,sizeof(line),"[%s]  %-20s  %06d",medals[i],ranking[i].name,ranking[i].score);
            int len=(int)strlen(line), x=cx-len/2;
            gotoxy(x,oy); set_color(posCol[i]); printf("%s",line); set_color(C_RESET); fflush(stdout);
            /* Barra proporcional */
            draw_rank_bar(cx-10, oy+1, 20, ranking[i].score, max_sc);
        }
    }

    draw_separator_double(L,B-2,R,14);
    {
        char f[]="ENTER / ESC     VOLTAR AO MENU";
        int len=(int)strlen(f), x=cx-len/2;
        gotoxy(x,B-1); set_color(8); printf("%s",f); set_color(C_RESET); fflush(stdout);
    }
    rankingNeedsRedraw=0;
}

/* ========================= GAME OVER ========================= */

void render_gameover_screen(void) {
    if (gameoverNeedsRedraw) {
        clear_screen();
        int L=12, R=67, T=2, B=28;

        set_color(12);
        gotoxy(L,T); printf("%s",BOX_TLH); for(int x=L+1;x<R;x++) printf("%s",BOX_DH); printf("%s",BOX_TRH);
        gotoxy(L,B); printf("%s",BOX_BLH); for(int x=L+1;x<R;x++) printf("%s",BOX_DH); printf("%s",BOX_BRH);
        for(int y=T+1;y<B;y++){gotoxy(L,y);printf("%s",BOX_DV);gotoxy(R,y);printf("%s",BOX_DV);}
        set_color(C_RESET); fflush(stdout);

        for(int y=T+1;y<B;y++){gotoxy(L+1,y);for(int x=L+1;x<R;x++) putchar(' ');}fflush(stdout);

        int cx=(L+R)/2;
        {char t[]="G A M E   O V E R"; int l=(int)strlen(t), x=cx-l/2; gotoxy(x,T+1); set_color(12); printf("%s",t); set_color(C_RESET); fflush(stdout);}

        draw_separator_double(L,T+2,R,12);

        int elapsed=(int)((pauseStart>startTime?pauseStart-startTime:time(NULL)-startTime)-pausedSeconds);
        if(elapsed<0) elapsed=0;
        char buf[48];
        snprintf(buf,sizeof(buf),"SCORE     >>   %06d",score); {int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+4);set_color(14);printf("%s",buf);set_color(C_RESET);fflush(stdout);}
        snprintf(buf,sizeof(buf),"NIVEL     >>   %d",level);   {int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+6);set_color(10);printf("%s",buf);set_color(C_RESET);fflush(stdout);}
        snprintf(buf,sizeof(buf),"TEMPO     >>   %02d:%02d",elapsed/60,elapsed%60);{int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+8);set_color(13);printf("%s",buf);set_color(C_RESET);fflush(stdout);}
        snprintf(buf,sizeof(buf),"FRUTAS    >>   %d",fruitsEaten);{int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+10);set_color(11);printf("%s",buf);set_color(C_RESET);fflush(stdout);}
        snprintf(buf,sizeof(buf),"COMBO     >>   %dx",comboCount);{int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+12);set_color(12);printf("%s",buf);set_color(C_RESET);fflush(stdout);}
        snprintf(buf,sizeof(buf),"MODO      >>   %s",autoMode?"BFS AUTO":"MANUAL");{int l=(int)strlen(buf),x=cx-l/2;gotoxy(x,T+14);set_color(autoMode?9:10);printf("%s",buf);set_color(C_RESET);fflush(stdout);}

        if(score>0&&score>=best_score()) {
            draw_separator_double(L,T+15,R,14);
            char nr[]="* *  N O V O   R E C O R D E  * *";
            int l=(int)strlen(nr),x=cx-l/2; gotoxy(x,T+16); set_color(14); printf("%s",nr); set_color(C_RESET); fflush(stdout);
        }

        draw_separator_double(L,B-3,R,12);
        {char nav[]="W / S   MOVER        ENTER   CONFIRMAR";int l=(int)strlen(nav),x=cx-l/2;gotoxy(x,B-2);set_color(8);printf("%s",nav);set_color(C_RESET);fflush(stdout);}
        gameoverNeedsRedraw=0; gameoverLastIndex=-1;
    }

    if(gameoverLastIndex!=gameOverIndex) {
        int L=12,R=67,T=2,B=28,cx=(L+R)/2;
        const char *opts[]={"JOGAR  NOVAMENTE","VER  RANKING","VOLTAR  AO  MENU"};
        int hiCol[]={10,11,8};
        for(int i=0;i<3;i++) {
            int oy=B-6+i*2;
            gotoxy(L+2,oy); for(int x=L+2;x<R-1;x++) putchar(' ');
            if(i==gameOverIndex) {
                char line[40]; snprintf(line,sizeof(line),"[ %s ]",opts[i]);
                gotoxy(L+3,oy); set_color(hiCol[i]); printf("<<");
                gotoxy(R-4,oy); set_color(hiCol[i]); printf(">>");
                int len=(int)strlen(line),x=cx-len/2; gotoxy(x,oy); set_color(hiCol[i]); printf("%s",line);
            } else {
                int len=(int)strlen(opts[i]),x=cx-len/2; gotoxy(x,oy); set_color(8); printf("%s",opts[i]);
            }
        }
        set_color(C_RESET); fflush(stdout);
        gameoverLastIndex=gameOverIndex;
    }
}

/* ========================= INPUT ========================= */

void input_menu(GameState *state) {
    if(!_kbhit()) return;
    int k=_getch();
    if(k==0||k==224) {
        k=_getch();
        if(k==72){menuIndex--;if(menuIndex<0)menuIndex=3;}
        else if(k==80){menuIndex++;if(menuIndex>3)menuIndex=0;}
        return;
    }
    if(k=='w'||k=='W'){menuIndex--;if(menuIndex<0)menuIndex=3;}
    else if(k=='s'||k=='S'){menuIndex++;if(menuIndex>3)menuIndex=0;}
    else if(k=='1'){autoMode=0;init_game();menuNeedsRedraw=1;*state=STATE_PLAYING;}
    else if(k=='2'){autoMode=1;init_game();menuNeedsRedraw=1;*state=STATE_PLAYING;}
    else if(k=='3'){rankingNeedsRedraw=1;*state=STATE_RANKING;}
    else if(k=='4'||k==27){*state=STATE_EXIT;}
    else if(k==13) {
        if(menuIndex==0){autoMode=0;init_game();menuNeedsRedraw=1;*state=STATE_PLAYING;}
        else if(menuIndex==1){autoMode=1;init_game();menuNeedsRedraw=1;*state=STATE_PLAYING;}
        else if(menuIndex==2){rankingNeedsRedraw=1;*state=STATE_RANKING;}
        else{*state=STATE_EXIT;}
    }
}

void input_ranking(GameState *state) {
    if(!_kbhit()) return;
    int k=_getch();
    if(k==13||k==27||k=='m'||k=='M'){menuNeedsRedraw=1;*state=STATE_MENU;}
}

void input_postrank(GameState *state) {
    /* [MOD 2] Qualquer tecla sai do ranking pos-partida e vai para game over */
    if(!_kbhit()) return;
    _getch();
    gameOverIndex=0; gameoverNeedsRedraw=1;
    *state=STATE_GAMEOVER;
}

void input_game(GameState *state) {
    if(!_kbhit()) return;
    int k=_getch();
    if(k==0||k==224) {
        k=_getch();
        if(!autoMode) {
            if(k==72&&dir!=DIR_DOWN)  nextDir=DIR_UP;
            else if(k==77&&dir!=DIR_LEFT)  nextDir=DIR_RIGHT;
            else if(k==80&&dir!=DIR_UP)    nextDir=DIR_DOWN;
            else if(k==75&&dir!=DIR_RIGHT) nextDir=DIR_LEFT;
        }
        return;
    }
    if(!autoMode) {
        if((k=='w'||k=='W')&&dir!=DIR_DOWN)  nextDir=DIR_UP;
        else if((k=='d'||k=='D')&&dir!=DIR_LEFT)  nextDir=DIR_RIGHT;
        else if((k=='s'||k=='S')&&dir!=DIR_UP)    nextDir=DIR_DOWN;
        else if((k=='a'||k=='A')&&dir!=DIR_RIGHT) nextDir=DIR_LEFT;
    }
    if(k=='p'||k=='P') {
        if(!paused){
            paused=1; pauseStart=time(NULL); update_side_panel(); draw_pause_overlay();
        } else {
            paused=0; pausedSeconds+=(int)(time(NULL)-pauseStart);
            fruit_move_timer=time(NULL); /* [MOD 5] reseta timer ao despausar */
            clear_pause_overlay(); update_side_panel();
        }
    } else if(k=='q'||k=='Q') { menuNeedsRedraw=1; *state=STATE_MENU; }
    else if(k=='v'||k=='V') {
        showBfsPath=!showBfsPath;
        if(!showBfsPath) { for(int i=0;i<bfs_path_len;i++) { int px=bfs_path[i].x,py=bfs_path[i].y; if(!is_on_snake(px,py)&&fruit_at(px,py)<0&&!is_obstacle(px,py)) erase_cell(px,py); } }
        else draw_bfs_path_overlay();
    } else if(k=='g'||k=='G') {
        showBfsVisit=!showBfsVisit;
        if(!showBfsVisit) { clear_bfs_overlay(); draw_all_obstacles(); for(int i=0;i<FRUIT_COUNT;i++) draw_fruit(i); for(int i=snakeLen-1;i>=0;i--){if(i==0)draw_head(snake[i].x,snake[i].y);else draw_body(snake[i].x,snake[i].y);} if(showBfsPath) draw_bfs_path_overlay(); }
        else draw_bfs_visited_overlay();
    } else if(k=='t'||k=='T') { autoMode=!autoMode; update_side_panel(); }
}

void input_gameover(GameState *state) {
    if(!_kbhit()) return;
    int k=_getch();
    if(k==0||k==224){k=_getch();if(k==72)gameOverIndex=0;else if(k==80){gameOverIndex++;if(gameOverIndex>2)gameOverIndex=2;}return;}
    if(k=='w'||k=='W'){if(gameOverIndex>0)gameOverIndex--;}
    else if(k=='s'||k=='S'){if(gameOverIndex<2)gameOverIndex++;}
    else if(k==13) {
        if(gameOverIndex==0){init_game();gameoverNeedsRedraw=1;menuNeedsRedraw=1;*state=STATE_PLAYING;}
        else if(gameOverIndex==1){postrankNeedsRedraw=1;*state=STATE_POSTRANK;}
        else{menuNeedsRedraw=1;gameoverNeedsRedraw=1;*state=STATE_MENU;}
    }
}

/* ========================= MAIN ========================= */

int main(void) {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    hConsole=GetStdHandle(STD_OUTPUT_HANDLE);
    if(hConsole==INVALID_HANDLE_VALUE){printf("Erro ao obter o console.\n");return 1;}

    COORD bufSize={(SHORT)CON_COLS,(SHORT)CON_ROWS};
    SetConsoleScreenBufferSize(hConsole,bufSize);
    SMALL_RECT winRect={0,0,(SHORT)(CON_COLS-1),(SHORT)(CON_ROWS-1)};
    SetConsoleWindowInfo(hConsole,TRUE,&winRect);
    SetConsoleTitleA("SNAKE BFS - Cobra Inteligente");

    srand((unsigned int)time(NULL));
    hide_cursor();

    GameState state=STATE_MENU;

    while(state!=STATE_EXIT) {

        if(state==STATE_MENU) {
            render_menu_screen();
            input_menu(&state);
            Sleep(30);
        }
        else if(state==STATE_RANKING) {
            render_ranking_screen();
            input_ranking(&state);
            Sleep(50);
        }
        else if(state==STATE_POSTRANK) {
            /* [MOD 2] Estado exclusivo para ranking pos-partida */
            render_postrank_screen();
            input_postrank(&state);
            Sleep(50);
        }
        else if(state==STATE_PLAYING) {
            input_game(&state);
            if(state!=STATE_PLAYING) continue;

            if(!paused) {
                update_game();

                if(gameOver) {
                    anim_death();

                    /* Solicita nome */
                    char name[32];
                    show_cursor();
                    gotoxy(0, HEIGHT+2);
                    set_color(14); printf("  Digite seu nome: "); fflush(stdout);
                    set_color(15);
                    if(fgets(name,sizeof(name),stdin)!=NULL) trim_newline(name);
                    else strcpy(name,"Jogador");
                    if(strlen(name)==0) strcpy(name,"Jogador");

                    /* Salva nome atual para exibir no ranking pos-partida */
                    strncpy(current_player_name, name, 31);
                    current_player_name[31]='\0';

                    /* Insere no ranking */
                    insert_ranking(name, score);
                    hide_cursor();

                    /*
                     * [MOD 2] Em vez de ir direto para STATE_GAMEOVER,
                     * vai primeiro para STATE_POSTRANK (ranking pos-partida)
                     * O jogador ve sua posicao no ranking antes do game over
                     */
                    postrankNeedsRedraw=1;
                    state=STATE_POSTRANK;

                } else {
                    int sp=autoMode?(speedMs>80?80:speedMs):speedMs;
                    Sleep(sp);
                }
            } else {
                Sleep(50);
            }
        }
        else if(state==STATE_GAMEOVER) {
            render_gameover_screen();
            input_gameover(&state);
            Sleep(50);
        }
    }

    show_cursor(); clear_screen(); set_color(C_RESET);
    return 0;
}
