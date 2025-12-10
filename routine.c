#include "philo.h"

void take_forks(t_philo *philo)
{
    if(philo->id % 2 == 0)
    {
        usleep(100);
        pthread_mutex_lock(&philo->data->forks[philo->right]);
        pthread_mutex_lock(&philo->data->forks[philo->left]);
    }
    else
    {
        pthread_mutex_lock(&philo->data->forks[philo->left]);
        pthread_mutex_lock(&philo->data->forks[philo->right]);
    }
}

void ft_usleep(long duration, t_data *data)
{
    long  start;
    int alive;

    start = get_time_ms();
    while (get_time_ms() - start < duration)
    {
        pthread_mutex_lock(&data->alive_mutex);
        alive = data->alive;
        pthread_mutex_unlock(&data->alive_mutex);
        if (!alive)
            break;
        usleep(50);
    }
}

void *philo_routine(void *arg)
{
    t_philo *philo = (t_philo *)arg;
    if (philo->id % 2 == 0)
        usleep(500); 
    while(1)
    {
        pthread_mutex_lock(&philo->data->alive_mutex);
        if(!philo->data->alive)
        {
            pthread_mutex_unlock(&philo->data->alive_mutex);
            break;
        }
        pthread_mutex_unlock(&philo->data->alive_mutex);
        take_forks(philo);
        pthread_mutex_lock(&philo->data->meal_mutex);
        philo->last_meal = get_time_ms();
        pthread_mutex_unlock(&philo->data->meal_mutex);
        philo_print(philo, 1);
        ft_usleep(philo->data->time_to_eat, philo->data);
        pthread_mutex_unlock(&philo->data->forks[philo->left]);
        pthread_mutex_unlock(&philo->data->forks[philo->right]);
        philo_print(philo, 2);
        ft_usleep(philo->data->time_to_sleep, philo->data);
    }
    return (NULL);
}

void philo_threads(t_philo *philos, pthread_t *monitor, int nb_philos)
{
    int i;
    
    i = 0;
    while(i < nb_philos)
    {
        pthread_create(&philos[i].thread, NULL, philo_routine, &philos[i]);
        i++;
    }
    i = 0;
    while(i < nb_philos)
    {
        pthread_join(philos[i].thread, NULL);
        i++;
    }
    pthread_join(*monitor, NULL);
}