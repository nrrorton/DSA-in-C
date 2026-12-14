
#include <stdio.h>
#include <stdlib.h>
#define N 7
#define K 5


int bin[N];
int count = 0;
int numCalls = 0; // the number of times we call the recursive function


void printBin()
{
    int i;
    for (i = 0; i < N; i++)
        printf("%d", bin[i]);
    printf("\n");
}
int sum()
{
    int ans = 0, i;
    for (i = 0; i < N; i++)
        ans += bin[i];
    return ans;
}
void GenStrings(int pos, int weight)
{
    numCalls++;
    if (pos == N)
    {
        if (weight == K) {
            count++;
            printBin();
        }
        
    }
    else
    {
        // Only add a 0 if it won't make there be too many 0's
        if (pos - weight < N - K) {
            bin[pos] = 0;
            GenStrings(pos + 1, weight);
        }
        
        // Only add a 1 if it won't overweight the strings
        if (weight < K) {
            bin[pos] = 1;
            GenStrings(pos + 1, weight + 1);
        }
        
    }
}
int main()
{
    GenStrings(0, 0);
    printf("Total strings: %d \n", count);
    printf("Recursive calls: %d \n", numCalls);
    return 0;
}
