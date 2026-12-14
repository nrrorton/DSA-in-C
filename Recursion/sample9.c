#include <stdio.h>

int x[4];
int p[4];

void Initialize() {

    p[0] = 8;
    p[1] = 4;
    p[2] = 2;
    p[3] = 1;
}

void GenValues(int position)
{
    int value;
    if (position == 4)
    {
        value = p[0] * x[0] + p[1] * x[1] + p[2] * x[2] + p[3] * x[3];

        if (value % 2 == 1) {
            printf("%d\n", value);
        }
        
    }
    else
    {
        x[position] = 0;
        GenValues(position + 1);
        x[position] = 1;
        GenValues(position + 1);
    }
}
int main()
{
    Initialize();
    GenValues(0);
    return 0;
}