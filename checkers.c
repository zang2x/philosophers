#include "philo.h"

void    philo_print(t_philo *philos, int n)
{
    long time;

    pthread_mutex_lock(&philos->data->print_mutex);
    if (!check_alive(philos) && n != 3)
    {
        pthread_mutex_unlock(&philos->data->print_mutex);
        return;
    }
    time = get_time_ms() - philos->data->time_start;
    if(n == 1)
        printf("%ld - Philo %d esta comiendo.\n", time, philos->id);
    else if(n == 2)
        printf("%ld - Philo %d esta durmiendo.\n", time, philos->id);
    else
        printf("%ld - Philo %d ha muerto.\n", time, philos->id);
    pthread_mutex_unlock(&philos->data->print_mutex);
}

int check_alive(t_philo *philo)
{
    pthread_mutex_lock(&philo->data->alive_mutex);
    if (!philo->data->alive)
    {
        pthread_mutex_unlock(&philo->data->alive_mutex);
        return(0);
    }
    pthread_mutex_unlock(&philo->data->alive_mutex);
    return(1);
}
void *monitor_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    int i;

    while(1)
    {
        i = 0;
        while(i < philo->data->nb_philos)
        {
            pthread_mutex_lock(&philo->data->meal_mutex);
            if(!check_alive(philo) || get_time_ms() - philo[i].last_meal > philo->data->time_to_die)
            {   
                pthread_mutex_unlock(&philo->data->meal_mutex);
                pthread_mutex_lock(&philo->data->alive_mutex);
                philo->data->alive = 0;
                pthread_mutex_unlock(&philo->data->alive_mutex);
                philo_print(&philo[i], 3);
                return(NULL);
            }
            pthread_mutex_unlock(&philo->data->meal_mutex);
            i++;
        }
        usleep(2000);
    }
    return(NULL);
}
