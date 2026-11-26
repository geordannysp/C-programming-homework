# include <stdio.h>
# include <stdlib.h>
# include <time.h>

int action(char);
int attack(void);
int heal(void);

double calculate_final_score(float, float);

int get_mob_action(void);
int game_loop(int, int, int, float);
int random_number(int, int);

int main()
{

  srand(time(0));

  int player_initial_health = 40;
  int mob_initial_health    = 40;

  float starting_score = (float)100;
  
  puts("Welcome to THE GAME");
  game_loop(player_initial_health,  mob_initial_health, 0, starting_score);

  return 0;
}


int game_loop(int health_player, int health_mob, int action_mob, float score){

  // if action_mob [1, 7)  mob should attack
  // if action_mob [7, 10) mob should heal
  // if action_mob = 10 the fight should end
  
  if (action_mob >= 1 && action_mob < 7) {

    printf("The monster have decided to break you ass\n");

    int mob_attack = attack();

    printf("The monster's attack has a power of %d\n", mob_attack);
    health_player -= mob_attack;

    if (health_player <= 0) {
      puts("You loss :'c");
      return 0;
    }

    printf("Your health after the hit is %d\n", health_player);

  }

  else if (action_mob >= 7 && action_mob < 10 ) {

    printf("The monster has decided to heal.\n");

    int mob_heal = heal();
    health_mob  += mob_heal;

    printf("The health of the monster after the healing is %d\n", health_mob);

  } else if (action_mob == 10) {
    puts("The monter decided to forgive you by running away\nYour win\n");

    double final_score = calculate_final_score((float)health_player, (float)score);
    printf("Your final score is: %d\n", final_score);
    return 0;
  }


  if (health_mob <= 0 || health_player <= 0) {
    puts("Invalid health for player/mob");
    return 0;
  }

  printf("current player health:%d\ncurrent monster health: %d\n", health_player, health_mob);

  puts("Select an option: attack/heal (a/h)");

  char choice;


  scanf(" %c", &choice);

  if (choice == 'a') {

    printf("You have chosen to attack the monster\n");

    int attack_portcentage = attack();
    printf("Your attack has a power of %d\n", attack_portcentage);

    health_mob  -= attack_portcentage;


    if (health_mob <= 0) {

      puts("The monster has been defeated");


      puts("You won!! :D\nThe monster said GG's Well play");

      double final_score = calculate_final_score(health_player, score);
      printf("Your final score is: %d\n", final_score);

      return 0;
    }

    printf("The monster health after the hit is %d\n", health_mob);

    int new_move_mob = get_mob_action();

    return game_loop(health_player, health_mob, new_move_mob, score/2);
  }

  if (choice == 'h') {

    printf("You have chosen to heal yourself\n");
    int heal_porcentage = heal();

    printf("You heal has a power of :%d\n", health_player);
    health_player  += heal_porcentage;


    printf("Health after healing %d", health_player);
    int new_move_mob = get_mob_action();


    return game_loop(health_player, health_mob, new_move_mob, score/2);
  }

  return 0;

}

int random_number(int max_number, int min_number){
  int number = rand() % max_number + min_number;
  return number;
}

int get_mob_action(void) {

  int max_action_number = 10;
  int min_action_number = 1;
  int action = random_number( max_action_number, min_action_number);

  return action;
}

int attack(void) {

    int max_damage  = 40;
    int min_damage  = 5;

    int damage_porcentage = random_number(max_damage, min_damage);

    return damage_porcentage;
}

int heal(void){

    int max_heal  = 40;
    int min_heal  = 5;

    int heal_porcentage = random_number(max_heal, min_heal);

    return heal_porcentage;
}


double calculate_final_score(float health, float current_score) {

  double score = (current_score * health)*100;

  return score;
}

