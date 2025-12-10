#include <pthread.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <sys/time.h>
#include <limits.h>

typedef struct s_data
{
    long time_to_sleep;
    long time_to_eat;
    long time_to_die;
    long    time_start;
    long nb_philos;
    int alive;
    pthread_mutex_t *forks;
    pthread_mutex_t print_mutex;
    pthread_mutex_t meal_mutex;
    pthread_mutex_t alive_mutex;
} t_data;

typedef struct s_philo
{
    int id;
    long last_meal;
    int left;
    int right;
    pthread_t thread;
    t_data *data;
} t_philo;

void *monitor_routine(void *arg);
long     ft_atol(char *str);
void *philo_routine(void *arg);
void philo_data(t_philo *philos, int nb_philos, t_data *data);
void philo_threads(t_philo *philos, pthread_t *monitor , int nb_philos);
void philo_print(t_philo *philos, int n);
long get_time_ms(void);
int parse_data(long nb_philos, long time_to_die, long time_to_eat, long time_to_sleep);
void take_forks(t_philo *philo);
void init_mutex(t_data *data);
int check_args(int argc, char **argv);
int check_alive(t_philo *philo);