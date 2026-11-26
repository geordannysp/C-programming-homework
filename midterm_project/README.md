My name is Geordanny and my student id: 00348504.

My game has no rules. The game is based on two action attack and heal. 
You can only do one of these until the game ends on a victory or defeat.

The recursion is based on one function called game_loop(). It take the initial
values to start the game that are player_health, mob_health, mob_action, and score.

The things that make it stop are if the initial values of health_mob or health_player
are <= 0. Every time an attack happens the function checks if either the player or mob died returning 0.

The biggest challenge was to find a way to implement the 3Th data type, since already
had a good chunk of logic made. I started to code without taking all of the requirements 
in mind, only taking in mind the recursion logic. This end up on me only having health and attack into consideration. I decided to go with a simple score system like in the example provided this cause a really strange bug.
The bug is that some how I am getting negatives number on the score. Although I am only doing division and multiplication, and the only subtraction happens then the attack function is called. I tried using the fabs function 
from the math.h but it didn't work for someone reason? link of the function [here](https://en.cppreference.com/c/numeric/math/fabs). I also tried adding 1000 to the values pass to the calculate_final_socre function but it didn't do anything. I thought that I could used an unsigned integer for the score so I can be 100% sure that will never be negative, but I decided to don't do it since I think the game works decent. The negative number only happens sometimes. The idea of keep working on it is appealing by either asking on the professor, people internet or going to the tutoring center, but I don't want to bother with technicalities that I am the only one interest on.

I also had a problem with scanf where it wouldn't stop the recursion.

Example:
scanf("%c", &foo);

I manage to fix using the trick that was given in class of adding an space of just adding an space.
scanf( "%c", &choice);

I also found a stackoverflow question where someone had a similar problem and where the solution is provided.
https://stackoverflow.com/questions/3744776/simple-c-scanf-does-not-work
While I was coding this game I used knowledge from the first chapter of the C programming

The idea of having the mob to do two actions has a reinterpretation of the attack and heal. The idea of having
a possibility of the mob to run was suggested by one of my classmates Santos. I also shared with him an initial non-working example of this game for his reference.

