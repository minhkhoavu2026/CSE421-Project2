#ifndef USERPROG_SYSCALL_H
#define USERPROG_SYSCALL_H

#define FILE_TABLE_SIZE 128

void syscall_init (void);
void is_bad_pointer(const void* pointer);
void is_bad_pointer4(const void* pointer);
void is_bad_buffer(const void* pointer, int size);
void is_bad_string (const char *pointer);
void exit (int status); 

static void halt (void); 
int exec (const char* cmd_line); 
bool create (const char* file, unsigned initial_size);   // Not done yet. 

bool remove (const char *file); 
int open (const char *file); 
int filesize (int fd); 
int read (int fd, void *buffer, unsigned size);          // Not done yet.  
int write (int fd, const void *buffer, unsigned size);   // Not done yet.  
void seek (int fd, unsigned position);                   // Not done yet.  
unsigned tell (int fd);                                  // Not done yet.  
void close (int fd);
#endif /* userprog/syscall.h */
