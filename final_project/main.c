
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>

typedef struct
{
  
  int	 maxNumberUrgencies;
  int    maxNumberFlights;
  int    maxNumberLocations;

  char **arrayLocations;
  int   *arrayFlightMinutes;
  int   *arrayUrgencies;

  int	 numberUrgencies;
  int    numberFlights;
  int    numberLocations;

} Queque;

// ask stuff
char   *askLocation      ();
int     askFlightMinutes ();
int     askInt           ();
int     askUrgencyLevel  ();
size_t	askArraySize     ();

// print stuff
void    printFlights   (Queque*);
void    printIntArray  (int*, int );
void    printLocations (Queque*);
void    printQueque    (Queque*);
void    printUrgencies (Queque*);

// allocate memory
char**	allocateLocationsArray     (Queque*);
int*	allocateFlightMinutesArray (Queque*);
int*	allocateUrgenciesArray     (Queque*);

// multiple insert
void    insertUrgencies     (Queque*);
void    insertFlightMinutes (Queque*);
void    insertLocations     (Queque*);

// single insert
void    insertUrgency      (Queque*);
void    insertFlightMinute (Queque*);
void    insertLocation     (Queque*);

int main()
{

  Queque currentQueque =
	{

	  .maxNumberFlights   = 0,
	  .maxNumberLocations = 0,
	  .maxNumberUrgencies = 0,
	  // when I did this and worked I was shock.

	  .arrayFlightMinutes = allocateFlightMinutesArray(&currentQueque),
	  .arrayLocations     = allocateLocationsArray(&currentQueque),
	  .arrayUrgencies     = allocateUrgenciesArray(&currentQueque),
	  
	  .numberFlights   = 0,
	  .numberLocations = 0,
	  .numberUrgencies = 0,
	};

  insertUrgency(&currentQueque);
  insertFlightMinute(&currentQueque);

  printQueque(&currentQueque);

  return 0;
}

size_t askArraySize ()
{
  bool isValidSize = false;
  size_t size = 0;

  while (!isValidSize)
	{
	  scanf(" %d", &size);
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
int* allocateFlightMinutesArray (Queque *q)
{

  puts("Insert max number of flights you want to have on the current queque");
  size_t size  = askArraySize();
  int *flights = calloc(size, sizeof(int));
  q->maxNumberFlights = size;

  return flights;
}

char** allocateLocationsArray (Queque *q)
{

  puts("Insert the max number of locations for the current queque");
  size_t size = askArraySize();
  char** arrayLocations    = calloc(size, sizeof(char));
  
  q->maxNumberLocations = size;

  return arrayLocations;
}

int* allocateUrgenciesArray (Queque *q)
{
  
  puts("Insert the max number for the current queque");
  size_t size = askArraySize();
  int *arrayUrgencies      = calloc(size, sizeof(int));

  q->maxNumberUrgencies = size;

  return arrayUrgencies;
}

// insert
void insertUrgencies(Queque *q)
{


  printf("The current ammount urgencies is: %d\n", q->numberUrgencies);

  puts("How many urgencies you want to add on the queqe?");

  int urgencies = askInt();

  for(int i = 1; i <= urgencies; i++)
	{
	  puts("What is the level of this urgency?");
	  q->arrayUrgencies[q->numberUrgencies] = askUrgencyLevel();
	  q->numberUrgencies++;
	  printUrgencies(q);
	}
}

void insertFlightMinutes(Queque *q)
{

  puts("How many flight you want to add on the queqe?");
  printf("The current ammount flights is: %d\n", q->numberFlights);

  int flights = askInt();
  
  for(int i = 1; i <= flights; i++)
	{
	  puts("How long will this flight take?");
	  q->arrayUrgencies[q->numberFlights] = askFlightMinutes();
	  q->numberFlights++;
	  printFlights(q);
	}
}

void insertUrgency(Queque *q)
{

  puts("What is the level of this urgency");
  q->arrayUrgencies[q->numberUrgencies] = askUrgencyLevel();
  q->numberUrgencies++;
  printIntArray(q->arrayUrgencies, q->numberUrgencies);
}

void insertFlightMinute(Queque *q)
{
  
  puts("How long will this flight take?");
  q->arrayFlightMinutes[q->numberFlights] = askFlightMinutes();
  q->numberFlights++
  printIntArray(q->arrayFlightMinutes, q->numberFlights);
}

void insertLocation(Queque *q)
{

  q->arrayLocations[q->numberLocations] = askLocation();
  printLocations(q);
  q->numberLocations++;
}


// ask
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

  bool isValidLocation = false;
  char *location = calloc(21, sizeof(char));

  while (!isValidLocation)
	{

	  scanf("%20s", &location);
	  int locationStringLength = strlen(location);

	  if (locationStringLength >= 1 && locationStringLength <= 20)
		{
		  isValidLocation = true;
		}
	  else
		{
		  puts("Invalid location name. Too large/small");
		}
	}
  return location;
}

int askInt()
{
  int number = 0;

  scanf(" %d", &number);
  return number;
}

// print

void printQueque (Queque *q)
{
  printf("Number of flights   : %d\n", q->numberFlights);
  printf("Number of urgencies : %d\n", q->numberUrgencies);
  printf("Number of locations : %d\n", q->numberLocations);

  printf("max number of flights   : %d\n", q->maxNumberFlights);
  printf("max number of urgencies : %d\n", q->maxNumberUrgencies);
  printf("max number of locations : %d\n", q->maxNumberLocations);

}

void printIntArray(int values[], int count)
{
  printf("\t{ ");
  for (int i = 0; i <= count - 1; i++) {
    if (i == count - 1)
	  {
		printf("%d", values[i]);
	  }
	else
	  {
		printf("%d, ", values[i]);
	  }
  }
  printf(" }\n");
}

void printUrgencies (Queque * q)
{
  int* urgergenciesArray = q->arrayUrgencies;
  int numberOfUrgencies = q->numberUrgencies;

  puts("The current urgency levels are:");
  printIntArray(urgergenciesArray, numberOfUrgencies);
}

void printFlights (Queque *q)
{

  int *flightsArray  = q->arrayUrgencies;
  int numberOfFlight = q->numberFlights;

  puts("The current flights are:");

  printIntArray(flightsArray, numberOfFlight);

}

void printLocations(Queque *q)
{
  for (int i = 0; i <= q->numberLocations; i++)
	{
	  printf("Location: %s", q->arrayLocations[i]);
	}
}
