/* A small stand-in for the Flipper Zero API, just enough to run the game on a PC (see test/README in the main README). */
#pragma once
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define UNUSED(x) (void)(x)
#define FuriWaitForever 0xFFFFFFFFu
typedef enum { FuriStatusOk = 0, FuriStatusError = -1, FuriStatusErrorTimeout = -2 } FuriStatus;
typedef enum { FuriMutexTypeNormal, FuriMutexTypeRecursive } FuriMutexType;
typedef enum { FuriTimerTypeOnce, FuriTimerTypePeriodic } FuriTimerType;
typedef struct FuriMutex FuriMutex;
typedef struct FuriMessageQueue FuriMessageQueue;
typedef struct FuriTimer FuriTimer;
typedef void (*FuriTimerCallback)(void* context);

FuriMutex* furi_mutex_alloc(FuriMutexType type);
void furi_mutex_free(FuriMutex* m);
FuriStatus furi_mutex_acquire(FuriMutex* m, uint32_t timeout);
FuriStatus furi_mutex_release(FuriMutex* m);
FuriMessageQueue* furi_message_queue_alloc(uint32_t count, uint32_t size);
void furi_message_queue_free(FuriMessageQueue* q);
FuriStatus furi_message_queue_put(FuriMessageQueue* q, const void* msg, uint32_t timeout);
FuriStatus furi_message_queue_get(FuriMessageQueue* q, void* msg, uint32_t timeout);
FuriTimer* furi_timer_alloc(FuriTimerCallback cb, FuriTimerType type, void* context);
void furi_timer_free(FuriTimer* t);
FuriStatus furi_timer_start(FuriTimer* t, uint32_t ticks);
FuriStatus furi_timer_stop(FuriTimer* t);
uint32_t furi_get_tick(void);
uint32_t furi_kernel_get_tick_frequency(void);
void* furi_record_open(const char* name);
void furi_record_close(const char* name);
