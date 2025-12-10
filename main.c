#include "philo.h"

void free_all(t_philo *philos, t_data *data, int nb_philos)
{
    int i = 0;

    while (i < nb_philos)
    {
        pthread_mutex_destroy(&data->forks[i]);
        i++;
    }
    pthread_mutex_destroy(&data->print_mutex);
    pthread_mutex_destroy(&data->meal_mutex);
    pthread_mutex_destroy(&data->alive_mutex);
    free(philos);
    free(data->forks);
}

void philo_data(t_philo *philos, int nb_philos, t_data *data)
{
    int i;

    i = 0;
    while(i < nb_philos)
    {
        philos[i].data = data;
        philos[i].id = i + 1;
        philos[i].left = i;
        philos[i].last_meal = data->time_start;
        if((i + 1) == nb_philos)
            philos[i].right = 0;
        else
            philos[i].right = i + 1;
        i++;
    }
}

int init_args(t_data *data, char **argv)
{
    data->nb_philos = ft_atol(argv[1]);
    data->time_to_die = ft_atol(argv[2]);
    data->time_to_eat = ft_atol(argv[3]);
    data->time_to_sleep = ft_atol(argv[4]);
    data->alive = 1;
    data->time_start = get_time_ms();
    if (data->nb_philos == 1)
    {
        usleep(data->time_to_die * 1000);
    }    
    if(!parse_data(data->nb_philos, data->time_to_die, data->time_to_eat, data->time_to_sleep))
        return(0);
    return(1);
}

void init_mutex(t_data *data)
{
    int i;

    i = 0;
    pthread_mutex_init(&data->print_mutex, NULL);
    pthread_mutex_init(&data->meal_mutex, NULL);
    pthread_mutex_init(&data->alive_mutex, NULL);

    while(i < data->nb_philos)
    {
        pthread_mutex_init(&data->forks[i], NULL);
        i++;
    }
}
int main(int argc, char **argv)
{
    t_data data;
    t_philo *philos;
    pthread_t monitor;
    if (argc != 5 || !init_args(&data, argv) || !check_args(argc, argv))
    {
        printf("Invalid arguments.\n");
        return (1);
    }
    else
    {
        philos = malloc(data.nb_philos * sizeof(t_philo));
        if(!philos)
            return(1);
        data.forks = malloc(data.nb_philos * sizeof(pthread_mutex_t));
        if(!data.forks)
        {
            free(philos);
            return(1);
        }
        init_mutex(&data);
        philo_data(philos, data.nb_philos, &data);
        philo_threads(philos, &monitor, data.nb_philos);
        pthread_create(&monitor, NULL, monitor_routine, philos);
        free_all(philos, &data, data.nb_philos);
    }
}
