#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "matrix.h"

#define NUM_THREADS 2

typedef struct {
    unsigned int id;
    TMatrix *m, *n, *t;
} thread_arg_t;

/* the main function of threads */
static void * thread_main(void * p_arg) 
{

    // TODO
    thread_arg_t *arg = (thread_arg_t *)p_arg;
    int id = arg->id; //gets thread id
    TMatrix *m = arg->m;
    TMatrix *n = arg->n;
    TMatrix *t = arg->t;

    int start, end;
    
    if (id == 0) //thread works on first half if id = 0
    {
        start = 0;
        end = m->nrows / 2;
    } 
    else //thread works on second half if otherwise
    {
        start = m->nrows / 2;
        end = m->nrows;
    }

    for (int i = start; i < end; i++) //iterate over rows
    {
        for (int j = 0; j < m->ncols; j++) //iterate over collumns
        {
            t->data[i][j] = m->data[i][j] + n->data[i][j]; //add elements of m and n, store in t
        }
    }

    return NULL;
}

/* Return the sum of two matrices. The result is in a newly created matrix.
 *
 * If a pthread function fails, report error and exit.
 * Return NULL if something else is wrong.
 *
 * Similar to addMatrix, but this function uses 2 threads.
 */
TMatrix * addMatrix_thread(TMatrix *m, TMatrix *n) 
{
    // makes sure m and n are valid
    if (m == NULL || n == NULL || m->nrows != n->nrows || m->ncols != n->ncols)
        return NULL;

    TMatrix *t = newMatrix(m->nrows, m->ncols); //creates matrix
    if (t == NULL)
        return t;

    // TODO

    pthread_t threads[NUM_THREADS]; //array of thread ids
    thread_arg_t args[NUM_THREADS]; //array of structures

    for (int i = 0; i < NUM_THREADS; i++) //sets up each thread
    {
        args[i].id = i;
        args[i].m = m;
        args[i].n = n;
        args[i].t = t;

        if (pthread_create(&threads[i], NULL, thread_main, &args[i]) != 0) //create thread
        {
            //handle errors
            perror("pthread_create"); 
            freeMatrix(t);
            return NULL;
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) //wait for each thread to finish adding matrices
    {
        pthread_join(threads[i], NULL);
    }

    return t;
}
