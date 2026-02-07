#include <stdio.h>
#include <string.h>

int main(void)
{
    char m[100][100], *p, c, s[100];
    int nrcuv = 0, i = 0, j = 0;
    fgets(s, 100, stdin);
    s[strlen(s) - 1] = '\0';
    for (p = strtok(s, " "); p; p = strtok(NULL, " "))
    {
        nrcuv++;
        strcpy(m[i], p);
        i++;
    }
    strcpy(s, "");
    for (i = 0; i < nrcuv; i++)
    {
        if (strlen(m[i]) <= 9)
        {
            strcat(s, m[i]);
            j += strlen(m[i]);
        }
        else
        {
            s[j] = m[i][0];
            j++;
            c = strlen(m[i]) / 10 + '0';
            s[j] = c;
            j++;
            c = strlen(m[i]) % 10 + '0';
            s[j] = c;
            j++;
            s[j] = m[i][strlen(m[i]) - 1];
            j++;
            s[j] = '\0';
        }
        strcat(s, " ");
        j++;
    }
    s[strlen(s) - 1] = '\0';
    puts(s);
    return 0;
}
