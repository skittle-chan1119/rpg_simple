#include "tui.h"

typedef struct{
    char name[32];
    int hp;
    int max_hp;
    int atk;
    int position_x;
    int position_y;
} Character ;

enum Action{
    ActERROR = -1,
    ATTACK = 1,
    ABILITY = 2,
    HEALING = 3,
    RUN = 4
};

void clear_area(int x, int y, int width) {
    tui_move(x,y);
    for(int i = 0;i<width;i++) printf(" ");
}

Action get_choice(){
    int c = 0;
    clear_area(4,21,40);
    tui_move(4,21);
    tui_color(224,175,104);
    printf("action>");
    tui_reset();
    tui_show_cursor();
    tui_flush();

    if (scanf("%d", &c) !=1){
        c=-1;
    }
    while(getchar()!='\n');
    tui_hide_cursor();
    return(Action) c;
}

void draw_layout(){
    tui_clear();
    tui_color(122, 162, 247);
    tui_box(2,2,48,11);
    tui_box(2,13,48,4);
    tui_box(2,17,48,6);

    tui_color( 255, 255, 255);
    tui_move(4 ,3);printf("STAGE 1 - forest slime ");
    tui_move(4 ,18);printf("[1] attack             [2] ability");
    tui_move(4 ,20);printf("[3] healing            [4] Run");
    tui_reset();
    tui_flush();

}

void draw_slime(void) {
    int x = 18;
    tui_color(115, 218, 202); // 史萊姆青綠色
    tui_move(x, 6);  printf("    _____    ");
    tui_move(x, 7);  printf("  /       \\  ");
    tui_move(x, 8);  printf(" |  ●   ●  | ");
    tui_move(x, 9);  printf(" |   ───   | ");
    tui_move(x, 10); printf("  \\_______/  ");
    tui_reset();
    tui_flush();
}

void draw_hp_bar(int x, int y, int hp, int max_hp, int len) {
    if (hp < 0) hp = 0;
    int filled = (hp * len) / max_hp; // 注意：先乘再除避免整數除法歸零
    double ratio = (double)hp / max_hp;

    tui_move(x, y);
    if (ratio > 0.5)       tui_color(158, 206, 106); // 健康：綠
    else if (ratio > 0.25) tui_color(224, 175, 104); // 警告：黃
    else                   tui_color(247, 118, 142); // 危險：紅

    printf("HP [");
    for (int i = 0; i < len; i++) {
         printf(i < filled ? "█" : "░");
        
    }
    printf("] %3d/%3d", hp, max_hp);
    tui_reset();
    tui_flush();
}

void anime_hp_bar(int x,int y,int from,int to,int max_hp,int len){
    if(to<0) to = 0;
    if (from == to) return;
    int step = (from > to) ? -1:1;
    for(int hp = from;hp != to; hp += step){
        draw_hp_bar(x,y,hp, max_hp, len);
        SLEEP_MS(20);
    }
    draw_hp_bar(x,y,to, max_hp, len);
}

void player_attack(Character &player , Character &monster){
     Action act = get_choice();
    
        switch (act) {
            case ATTACK:
                monster.hp -= player.atk;
            break;
            case ABILITY:
               //todo ability();
            break;
            case HEALING:
                player.hp = player.hp+50<player.max_hp ? player.hp + 40 : player.max_hp;
            break;
            case RUN:
                //todo run();
            break;
            case ActERROR:
                //todo error;
            break;
        }
}

void monster_attack(Character &player , Character &monster){
    player.hp -= monster.atk;
};
int main(){
    Character player = {"player",120,120,60,3,3};
    Character slime = {"slime",100,100,50,18,20};
    tui_init();
    tui_hide_cursor();
    draw_layout();
    draw_slime();
    bool is_player_turn = true;
    while(player.hp > 0 && slime.hp > 0){
       
        int old_slime_hp = slime.hp;
        int old_player_hp = player.hp;
        if(is_player_turn) {
            player_attack(player , slime);
            is_player_turn = false;
        }
        else {
            monster_attack(player , slime);
            is_player_turn = true;
        }
        anime_hp_bar(4,4,old_slime_hp,slime.hp,slime.max_hp,20);
        anime_hp_bar(4,15,old_player_hp,player.hp,player.max_hp,16);
        //judge();
      

        
    }

    draw_hp_bar(4,15,player.hp,player.max_hp,20);
    draw_hp_bar(4,4,slime.hp,slime.max_hp,20);
    
    tui_show_cursor();
    tui_move(1,24);

    return 0;
}