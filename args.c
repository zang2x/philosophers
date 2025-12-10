#include "philo.h"

int parse_data(long nb_philos, long time_to_die, long time_to_eat, long time_to_sleep)
{
    long MAX_PHILOS;
    long MAX_TIME;

    MAX_PHILOS = 200;
    MAX_TIME = 1000000;

    if (nb_philos <= 0 || nb_philos > MAX_PHILOS)
        return (0);
    if (time_to_die <= 0 || time_to_die > MAX_TIME)
        return (0);
    if (time_to_eat <= 0 || time_to_eat > MAX_TIME)
        return (0);
    if (time_to_sleep <= 0 || time_to_sleep > MAX_TIME)
        return (0);
    return (1);
}

int is_number(char *str)
{
    int i = 0;
    if (!str[i])
        return (0);
    while (str[i])
    {
        if (str[i] < '0' || str[i] > '9')
            return (0);
        i++;
    }
    return (1);
}

int check_args(int argc, char **argv)
{
    int i = 1;
    while (i < argc)
    {
        if (!is_number(argv[i]))
            return (0);
        i++;
    }
    return (1);
}