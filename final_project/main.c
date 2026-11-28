


# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct
{

  char **arrayLocations;
  int   *arrayFlightMinutes;
  int   *arrayUrgencies;

  int numberCalls;
  int maxNumberCalls;
  int flightBudget;

} Queque;

typedef enum 
{

  EXIT,
  SHOW_QUEQUE,
  REPORT_CALL,
  DISPATCH_DRONE,
  INVALID_OPTION
  
} Option;


// ask stuff
char	*askLocation      ();
int		 askFlightMinutes ();
int		 askInt           ();
Option	 askOption        ();
int		 askQueque        (Queque*);
int		 askUrgencyLevel  ();
size_t	 askArraySize     ();


// print stuff
void    printQuequeMenu (Queque*);
void    printQueque     (Queque*);
void    printMenu       ();

// allocate memory
char**	allocateLocationsArray     ();
int*	allocateFlightMinutesArray ();
int*	allocateUrgenciesArray     ();

// insert
void    insertCall         (Queque*);
void    insertUrgency      (Queque*);
void    insertFlightMinute (Queque*);
void    insertLocation     (Queque*);

// delete
void deleteCall (Queque*);


// loop
void app(Queque*);

/*
  TODO: create an app loop
   Dispatch a drone (delete a specific call)
 */

int main()
{


  /* char *locations[] = {"MASS", "NY", "LA"}; */
  /* int minutes[]     = {20, 30, 25}; */
  /* int urgencies[]   = {2, 1, 3}; */

  /* Queque test = */
  /* { */
  /*   .arrayFlightMinutes = minutes, */
  /*   .arrayLocations     = locations, */
  /*   .arrayUrgencies     = urgencies, */
  /* .numberCalls		= 3, */
  /* .maxNumberCalls		= 20 */
  /* }; */

  /* deleteCall(&test); */
  /* printQueque(&test); */


  Queque currentqueque =
	{

    .arrayFlightMinutes = allocateFlightMinutesArray(),
    .arrayLocations     = allocateLocationsArray(),
    .arrayUrgencies     = allocateUrgenciesArray(),
	  
    .numberCalls = 0,
    .maxNumberCalls = 20,
	.flightBudget = 15

	};

  app(&currentqueque);

  return 0;
}

size_t askArraySize ()
{
  bool isValidSize = false;
  size_t size = 0;

  while (!isValidSize)
	{
	  scanf(" %ld", &size);
	  if (size >= 1 && size <= 20)
		{
		  isValidSize = true;
		}
	  else
		{
		  puts("Invalid size. Plase a valid Range: [1, 20]");
		}
	}

  return size;
}

// allocate thing
int *allocateFlightMinutesArray ()
{

  size_t size  = 20;
  int *flights = calloc(size, sizeof(int));

  return flights;
}

char **allocateLocationsArray ()
{

  size_t size = 21;
  char **arrayLocations = calloc(size, sizeof(char));

  return arrayLocations;
}

int* allocateUrgenciesArray ()
{
  
  size_t size = 20;
  int *arrayUrgencies = calloc(size, sizeof(int));

  return arrayUrgencies;
}

// insert
void insertCall(Queque *q)
{
  
  if (q->numberCalls == q->maxNumberCalls)
	{
	  puts("This queque is full");
	  return;
	}
  
  insertLocation(q);
  insertFlightMinute(q);
  insertUrgency(q);

  q->numberCalls++;
}


void insertUrgency(Queque *q)
{

  puts("What is the level of urgency of this call? [1,3]");
  q->arrayUrgencies[q->numberCalls] = askUrgencyLevel();
}

void insertFlightMinute(Queque *q)
{
  
  puts("How long will it take in minutes to go to this call?");
  q->arrayFlightMinutes[q->numberCalls] = askFlightMinutes();
}

void insertLocation(Queque *q)
{

  puts("What is the location of this call?");
  q->arrayLocations[q->numberCalls] = askLocation();
}

// delete
void deleteCall(Queque *q)
{

  int quequeId    = askQueque(q);
  int quequeIndex = quequeId -1;
  
  if (q->flightBudget >= q->arrayFlightMinutes[quequeIndex])
	{
	  for (int i = quequeIndex; i < q->numberCalls; i++)
		{
		  q->arrayLocations[i]     = q->arrayLocations[i + 1];
		  q->arrayUrgencies[i]     = q->arrayUrgencies[i + 1];
		  q->arrayFlightMinutes[i] = q->arrayFlightMinutes[i + 1];
		}

	  q->numberCalls--;
	}
  else
	{
	  puts("There is not buget for this call");
	  printf("flight burget :%d\n", q->flightBudget);
	  printf("flight time required by this call: %d", q->arrayFlightMinutes[quequeIndex]);

	}

}

// ask
Option askOption() 
{
  int option;
  printMenu();

  scanf(" %d", &option);

  switch (option)
	{
	case 0:
	  return EXIT;
	case 1:
	  return SHOW_QUEQUE;
	case 2:
	  return REPORT_CALL;
	case 3:
	  return DISPATCH_DRONE;
	default:
	  puts("Invalid option");
	}

  return INVALID_OPTION;
  
}

int askUrgencyLevel()
{

  bool isValidUrgencyLevel = false;
  int level = 0;

  while(!isValidUrgencyLevel)
	{
	  scanf(" %d", &level);

	  if (level >= 1 && level <= 3)
		{
		  isValidUrgencyLevel = true;
		}
	  else
		{
		  puts("Invalid urgency Level. Range [1,3]");
		}
	}

  return level;
}

int askFlightMinutes ()
{

  bool isValidMinutes = false;
  int minutes = 0;

  while(!isValidMinutes)
	{
	  
	  scanf(" %d", &minutes);

	  if (minutes >= 1 && minutes <= 60)
		{
		  isValidMinutes = true;
		}
	  else
		{
		  puts("Invalid number of minutes. Range [1, 60]");
		}
	}

  return minutes;
}

char *askLocation()
{

  char *location = calloc(21, sizeof(char));
  // forgeting about error handling

  scanf(" %s", location);


  return location;
}

int askInt()
{

  int number = 0;

  scanf(" %d", &number);
  return number;
}

int askQueque (Queque *q)
{

  printQuequeMenu(q);

  int quequeIndex = askInt();

  if (quequeIndex >= 1 && quequeIndex <= q->numberCalls +1)
	{
	  return quequeIndex;
	}
  return -1;

}

// print
void printQuequeMenu (Queque *q)
{

  if (q == NULL)
	{
	  puts("no queque to print.");
	  return;
	}
  else if (q->numberCalls == 0 )
	{
	  puts("no queque to print.");
	  return;
	}

  printf("|------------------------------------------|\n");
  printf("|%-8s| %-21s |%-8s |%-8s|\n", "ID",  "Location", "Minutes", "Urgency");
  printf("|------------------------------------------|\n");
  for (int i = 0; i < q->numberCalls; i++ )
	{
	  printf("|%-8d|%-21s |%-8d |%-8d|\n", i+1, q->arrayLocations[i], q->arrayFlightMinutes[i], q->arrayUrgencies[i]);
	}

  printf("-------------------------------------------\n");
  printf("Number of calls : %d\n", q->numberCalls);
}

void printQueque (Queque *q)
{

  if (q == NULL)
	{
	  puts("no queque to print.");
	  return;
	}

  printf("|------------------------------------------|\n");
  printf("|%-21s |%-8s |%-8s|\n", "Location", "Minutes", "Urgency");
  printf("|------------------------------------------|\n");
  for (int i = 0; i < q->numberCalls; i++ )
	{
	  printf("|%-21s |%-8d |%-8d|\n", q->arrayLocations[i], q->arrayFlightMinutes[i], q->arrayUrgencies[i]);
	}

  printf("-------------------------------------------\n");
  printf("Number of calls : %d\n", q->numberCalls);
}

void printMenu()
{

  printf("-------------------------------------------\n");
  printf("Options\n");
  printf("1: Show current Queque\n");
  printf("2: Report a call\n");
  printf("3: Dispatch drone\n");
  printf("0: Quit\n");
  printf("-------------------------------------------\n");
}

// loop
void app(Queque *q)
{
  
  int appShouldClose = false;

  while  (!appShouldClose)
	{
	  Option userOption = askOption();

	  switch (userOption)
		{
		case EXIT:
		  appShouldClose = true;
		  break;
		case SHOW_QUEQUE:
		  printQueque(q);
		  break;
		case REPORT_CALL:
		  insertCall(q);
		  break;
		case DISPATCH_DRONE:
		  deleteCall(q);
		  break;
		default:
		  puts("invalid option");
		}
	}

  free(q->arrayUrgencies);
  free(q->arrayFlightMinutes);
  free(q->arrayLocations);
  // memory has been free
}
