
#include <stdio.h>

int main()
{
    const int limit = 10;
    unsigned int count = 0;

    while (count < limit)
    {
        if (count == 5)
        {
            count++;
            continue;
        }

        count++;
    }

    return 0;
}
