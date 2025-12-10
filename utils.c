#include "philo.h"

long ft_atol(char *str)
{
    long result = 0;
    int i = 0;

    while (str[i] == ' ' || (str[i] >= 9 && str[i] <= 13))
        i++;

    int sign = 1;
    if (str[i] == '-' || str[i] == '+')
    {
        if (str[i] == '-')
            sign = -1;
        i++;
    }

    while (str[i] && (str[i] >= '0' && str[i] <= '9'))
    {
        if (result > (LONG_MAX - (str[i] - '0')) / 10)
            return (-1);
        result = result * 10 + (str[i] - '0');
        i++;
    }

    return (result * sign);
}
long get_time_ms(void)
{
    struct timeval tv;
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}
