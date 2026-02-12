#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include "matrix.h"

// Search TODO to find the locations where code needs to be completed

#define     NUM_THREADS     2

typedef struct {
    unsigned int id;
    TMatrix *m, *n, *t;
} thread_arg_t;

static void * thread_main(void * p_arg)
{
    thread_arg_t *thread_args = (thread_arg_t*) p_arg;
    int rows = thread_args->m->nrows;
    int cols = thread_args->m->ncols;
    
    const int rows_per_thread = (rows + NUM_THREADS - 1) / NUM_THREADS; //rows thread will process
    
    unsigned int start = thread_args->id * rows_per_thread; 
    unsigned int end = ((start + rows_per_thread) < (rows)) ? (start + rows_per_thread) : (rows);
    
    
    for (int i = start; i < end; ++i) //iterate over rows
    {
        for (int j = 0; j < thread_args->n->ncols; ++j) //iterate over columns
        {
            TElement sum = (TElement) 0; //cast to TElement

            for (int k = 0; k < cols; ++k) 
            {
                sum += thread_args->m->data[i][k] * thread_args->n->data[k][j]; // multiply row i and column j 
            }
            thread_args->t->data[i][j] = sum; //store values
        }
    }
    return NULL;
}

/* Return the product of two matrices.
 *
 * If any pthread function fails, report error and exit. 
 * Return NULL if anything else is wrong.
 *
 * Similar to mulMatrix, but with multi-threading.
 */
TMatrix * mulMatrix_thread(TMatrix *m, TMatrix *n)
{
    if (    m == NULL || n == NULL
         || m->ncols != n->nrows )
        return NULL;

    TMatrix * t = newMatrix(m->nrows, n->ncols);
    if (t == NULL)
        return t;

    // TODO
    pthread_t threads[NUM_THREADS]; //ids of each thread
    thread_arg_t thread_args[NUM_THREADS]; //arguments for each thread
    
    //set up arguments
    for (int i = 0; i < NUM_THREADS; i++) 
    {
        thread_args[i].id = i;
        thread_args[i].m = m;
        thread_args[i].n = n;
        thread_args[i].t = t;

        if (pthread_create(&threads[i], NULL, thread_main, &thread_args[i]) != 0) //new thread to execute function
        { 
            printf("pthread_create failed.");
            exit(1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++)  //wait for all threads to finish
    {
        if (pthread_join(threads[i], NULL) != 0) 
        {
            printf("pthread_join failed.");
            exit(1);
        }
    } 
    return t;
}