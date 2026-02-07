#include <stdio.h>
#include <string.h>

int main(void)
{
    char *p, sir[501] = {0}, m[251][251] = {0};
    int lmax = 0, nrcuv = 0, lung[251] = {0}, ok, i, j, ap[251] = {0};

    fgets(sir, 501, stdin);
    sir[strlen(sir) - 1] = '\0';

    for (i = 0, p = strtok(sir, " "); p; p = strtok(NULL, " "), i++, nrcuv++)
    {
        strcpy(m[i], p);
        lung[i] = strlen(m[i]);
        if (lmax < lung[i])
            lmax = lung[i];
    }

    strcpy(sir, "");

    for (i = 0; i < nrcuv; i++)
    {
        ok = 0;
        for (j = nrcuv; j > i; j--)
        {
            if (lung[i] == lung[j] && ap[j] == 0)
            {
                strcat(sir, m[j]);
                strcpy(m[j], m[i]);
                strcat(sir, " ");
                ok = 1;
                ap[j] = 1;
                break;
            }
        }
        if (!ok)
        {
            strcat(sir, m[i]);
            strcat(sir, " ");
        }
    }

    puts(sir);

    return 0;
}
