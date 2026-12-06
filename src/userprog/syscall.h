#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H

void syscall_init (void);
void is_bad_pointer(const void* pointer);
void is_bad_pointer4(const void* pointer);
void is_bad_buffer(const void* pointer, int size);
void is_bad_string (const char *pointer);
void exit (int status); 
#endif /* userprog/syscall.h */
