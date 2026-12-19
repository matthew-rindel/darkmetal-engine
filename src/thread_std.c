#include "quakedef.h"
#include "thread.h"
#include <threads.h>
#include <stdbool.h>
#include <assert.h>

typedef struct mutex
{
	mtx_t mtx;
	bool in_use;
	int locked_count;
} mutex;

static mutex mutexes[1024];


typedef struct condition
{
	cnd_t cnd;
	bool in_use;
} condition;

static condition conditions[256];


typedef struct thread
{
	thrd_t thread;
	bool in_use;
} thread;

static thread threads[256];

static mutex* Mutex_FromPtr(void* mtx);

int Thread_Init(void)
{
	return 0;
}

void Thread_Shutdown(void)
{

}

qboolean Thread_HasThreads(void)
{
	return true;
}

void* Thread_CreateMutex()
{
	for (int i = 0; i < (int)(sizeof(mutexes) / sizeof(mutexes[0])); ++i)
	{
		if (mutexes[i].in_use)
			continue;

		if (mtx_init(&mutexes[i].mtx, mtx_plain | mtx_recursive) != thrd_success)
			return NULL;

		mutexes[i].in_use = true;
		mutexes[i].locked_count = 0;
		return &mutexes[i].mtx;
	}

	return NULL;
}

void Thread_DestroyMutex(void *mtx)
{
	mutex *m = Mutex_FromPtr(mtx);
	if (!m)
	{
		return;
	}

	assert(m->locked_count == 0);
	mtx_destroy(&m->mtx);
	m->locked_count = 0;
	m->in_use = false;
}

int Thread_LockMutex(void *mtx)
{
	mutex *m = Mutex_FromPtr(mtx);
	if (!m)
	{
		return -1;
	}

	if (mtx_lock(&m->mtx) != thrd_success)
	{
		return -1;
	}

	m->locked_count++;
	return 0;
}

int Thread_UnlockMutex(void *mtx)
{
	mutex *m = Mutex_FromPtr(mtx);
	if (!m)
	{
		return -1;
	}

	if (m->locked_count <= 0)
	{
		return 0;
	}

	if (mtx_unlock(&m->mtx) != thrd_success)
	{
		return -1;
	}

	m->locked_count--;
	return 0;
}


void* Thread_CreateCond()
{
	for (int i = 0; i < (int)(sizeof(conditions) / sizeof(conditions[0])); ++i)
	{
		if (conditions[i].in_use)
			continue;

		if (cnd_init(&conditions[i].cnd) != thrd_success)
			return NULL;

		conditions[i].in_use = true;
		return &conditions[i].cnd;
	}

	return NULL;
}

void Thread_DestroyCond(void *cond)
{
	for (int i = 0; i < (int)(sizeof(conditions) / sizeof(conditions[0])); ++i)
	{
		if (&conditions[i].cnd == cond)
		{
			cnd_destroy(&conditions[i].cnd);
			conditions[i].in_use = false;
			break;
		}
	}
}

int Thread_CondSignal(void *cond)
{
	return cnd_signal((cnd_t*)cond);
}

int Thread_CondBroadcast(void *cond)
{
	return cnd_broadcast((cnd_t*)cond);
}

int Thread_CondWait(void *cond, void *mtx)
{
	mutex *m = Mutex_FromPtr(mtx);

	if (m)
	{
		m->locked_count = 0;
	}
		
	int result = cnd_wait((cnd_t*)cond, (mtx_t*)mtx);

	if (m && result == thrd_success)
	{
		m->locked_count = 1;
	}
		
	return result;
}

void *Thread_CreateThread(int (*fn)(void *), void *data)
{
	for (int i = 0; i < (int)(sizeof(threads) / sizeof(threads[0])); ++i)
	{
		if (threads[i].in_use)
			continue;

		if (thrd_create(&threads[i].thread, fn, data) != thrd_success)
			return NULL;

		threads[i].in_use = true;
		return &threads[i].thread;
	}

	return NULL;
}

int Thread_WaitThread(void *d, int retval)
{
	if (!d)
		return -1;

	for (int i = 0; i < (int)(sizeof(threads) / sizeof(threads[0])); ++i)
	{
		if (&threads[i].thread != d)
			continue;

		int result;
		if (thrd_join(threads[i].thread, &result) != thrd_success)
			return -1;

		threads[i].in_use = false;
		return result;
	}

	return -1;
}

static mutex* Mutex_FromPtr(void* mtx)
{
	for (int i = 0; i < (int)(sizeof(mutexes) / sizeof(mutexes[0])); ++i)
	{
		if (&mutexes[i].mtx == mtx)
		{
			return &mutexes[i];
		}
	}
	return NULL;
}