#include <stdio.h>

int readFile(char textFile[], char array[]) {
   FILE* file = fopen(textFile, "r");
   if (file == NULL) {
     return 0;
     printf("Datei nicht gefunden!\n");
   };
   
   fscanf(file, "%s", array);
   fclose(file);
   return 0;
}

int getPositionOfString(char array[], char c, int length) {
  for(int i=0; i<length; i++) {
    if(array[i] == c) return i;
  }
  return -1;
}

int main() {
  char text[1000];
  readFile("2.txt", text);
  printf("%s", text);
  const char sequenz[6] = "roygbv";
  int sCounter = 0;
  int steps = 0;
  int addedSteps = 0;
  int started = 0;
  for(int i=0; text[i] != '\0'; i++) {
    int nextFound = 0;
    while(nextFound == 0) {
      if (sCounter == 5) {
	sCounter = 0;
      } else {
	sCounter++;
      }

      if (started == 0 && sequenz[sCounter] == 'r') {
	started = 1;
	nextFound = 1;
	i = i -1;
	continue;
      }

      if (started == 1) {
	steps++;
	if (sequenz[sCounter] == text[i]) {
	   nextFound = 1;
	   break;
	}
      }
    }
    addedSteps = addedSteps + steps;
    steps = 0;
  }
  printf("%d\n", addedSteps);

  int counter[6];

  for(int i=0; i<6; i++) {
    counter[i] = 0;
  }
  
  for(int i=0; text[i] != '\0'; i++) {
    counter[getPositionOfString(sequenz, text[i], 6)]++;
  }

  steps=0;
  int i = 0;
  while(i>=0) {
    while(counter[i] != 0) {
      counter[i]--;
      steps = steps+6;
    }

    if(i == 0) {
      i = 6;
    }
    int j = i-1;
    if(j == 0) break;
      
    while(counter[j] == 0) {
      j--;
    }
    
    steps = steps+(6-(i-j));
    i = j;
    counter[i]--;
  }
  printf("%d", steps);
  return 0;
}

/*
switch (text[i]) {
    case 'r':
      counter[0]++;
      break;
    case 'o':
      counter = counter+1;
      break;
    case 'y':
      counter = counter+2;
      break;
    case 'g':
      counter = counter+3;
      break;
    case 'b':
      counter = counter+4;
      break;
    case 'v':
      counter = counter+5;
      break;
    default:
      printf("unbekannt\n");
    }

 */
