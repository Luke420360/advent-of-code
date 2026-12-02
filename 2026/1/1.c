#include <stdio.h>

int readFile(char textFile[], int array[]) {
   int i = 0;
   int foundLine = 1;
   FILE* file = fopen(textFile, "r");
   if (file == NULL) return 0;
   while (foundLine == 1) {
      foundLine = fscanf(file, "%d", &array[i]);
      if (foundLine ==1) i++;
  }
  fclose(file);
  return i;
}

int firstIndex(int amount, int number, int array[]) {
  for(int i = 0; i < amount; i++) {
    if (array[i] == number) {
      return i;
    }
  }
  return -1;
}


int main() {
  const int staticLength = 2014;
  int numbers[staticLength];
  int length =  readFile("1.txt", numbers);
  int counter[length];
  for(int i = 0; i<length; i++) {
    counter[i] = 0;
  }
  
  for(int i=0; i < length; i++) {
    counter[firstIndex(length,numbers[i], numbers)]++;
  }
  int sortedDESC[length];
  int uniqueCount = 0;
  for(int j = 0; j < length; j++){
    int highest = 0;
    int highestIndex = -1;
    for(int k = 0; k < length; k++) {
      if (counter[k] > highest) {
	highest = counter[k];
	sortedDESC[j] = numbers[k];
	highestIndex = k;
      }
    }
    if (highestIndex >= 0) {
      counter[highestIndex] = 0;
      uniqueCount++;
    }
  }
  

  

  int multiplyedMost = sortedDESC[0] * sortedDESC[1] * sortedDESC[2];

  printf("%d \n", multiplyedMost);

  int multiplyLeast = sortedDESC[uniqueCount-1] * sortedDESC[uniqueCount-2] * sortedDESC[uniqueCount-3];

  printf("%d\n", sortedDESC[uniqueCount-1]);
  printf("%d\n", sortedDESC[uniqueCount-2]);
  printf("%d\n", sortedDESC[uniqueCount-3]);

  printf("%d", multiplyLeast);
  return 0;
}
