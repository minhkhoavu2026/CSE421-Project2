#include "userprog/syscall.h"
#include "userprog/process.h"
#include <string.h> 
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "userprog/pagedir.h"
#include "devices/shutdown.h"
#include "filesys/file.h"
#include "filesys/filesys.h"

static void syscall_handler (struct intr_frame *);
static void syscall_halt (void); 
int syscall_exec (const char* cmd_line); 
bool syscall_create (const char* file, unsigned initial_size);   // Not done yet. 
bool syscall_remove (const char *file); 
int syscall_open (const char *file); 
int filesize (int fd); 
int syscall_read (int fd, void *buffer, unsigned size);          // Not done yet.  
int syscall_write (int fd, const void *buffer, unsigned size);   // Not done yet.  
void syscall_seek (int fd, unsigned position);                   // Not done yet.  
unsigned syscall_tell (int fd);                                  // Not done yet.  
void close (int fd);


#define FILE_TABLE_SIZE 128

void
syscall_init (void) 
{
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void
syscall_handler (struct intr_frame *f)  
{
    uint32_t *esp = f->esp;             // Get + check syscall number 
    is_bad_pointer4 (esp); 
    
    switch (*esp) 
    {
        case SYS_HALT: 
            syscall_halt (); 
            break; 
        case SYS_EXIT: 
            is_bad_pointer4 (esp + 1);  // Make sure status address is good
            exit ((int) esp[1]); 
            break; 
        case SYS_EXEC:
            is_bad_pointer4 (esp + 1);  // Make sure argument address is good
            f->eax = syscall_exec ((const char *) esp[1]); 
            break;
        case SYS_WAIT: 
            is_bad_pointer4 (esp + 1);  
            f->eax = process_wait ((tid_t) esp[1]); 
            break; 
        case SYS_CREATE:                // Not done yet.  
            is_bad_pointer4 (esp + 1); 
            is_bad_pointer4 (esp + 2); 
            f->eax = syscall_create ((const char *) esp[1], (unsigned) esp[2]); 
            break; 
        case SYS_REMOVE: 
            is_bad_pointer4 (esp + 1); 
            f->eax = syscall_remove ((const char *) esp[1]); 
            break; 
        case SYS_OPEN: 
            is_bad_pointer4 (esp + 1); 
            f->eax = syscall_open ((const char *) esp[1]); 
            break; 
        case SYS_FILESIZE: 
            is_bad_pointer4 (esp + 1); 
            f->eax = filesize ((int) esp[1]); 
            break; 
        case SYS_READ:                  // Not done yet. 
            is_bad_pointer4 (esp + 1); 
            is_bad_pointer4 (esp + 2); 
            is_bad_pointer4 (esp + 3); 
            f->eax = syscall_read ((int) esp[1], (void *) esp[2], (unsigned) esp[3]); 
            break;
        case SYS_WRITE:                 // Not done yet.  
            is_bad_pointer4 (esp + 1); 
            is_bad_pointer4 (esp + 2); 
            is_bad_pointer4 (esp + 3); 
            f->eax = syscall_write ((int) esp[1], (void *) esp[2], (unsigned) esp[3]); 
            break;
        case SYS_SEEK:                  // Not done yet.  
            is_bad_pointer4 (esp + 1); 
            is_bad_pointer4 (esp + 2); 
            syscall_seek ((int) esp[1], (unsigned) esp[2]); 
            break;
        case SYS_TELL:                  // Not done yet.  
            is_bad_pointer4 (esp + 1); 
            f->eax = syscall_tell ((int) esp[1]); 
            break;
        case SYS_CLOSE:
            is_bad_pointer4 (esp + 1); 
            close ((int) esp[1]); 
            break;
        default:                        // Invalid syscall number  
            exit (-1);                  
    }
}

void
is_bad_pointer4(const void *pointer){
    const uint8_t *last_byte= (const uint8_t*) pointer+3;
    is_bad_pointer(pointer);
    is_bad_pointer(last_byte);
}

void
is_bad_pointer(const void *pointer){
    //Null check
    if(pointer == NULL){
	exit(-1);
    }

    if(!is_user_vaddr(pointer)){
	exit(-1);
    }
    //mapping check
    if(pagedir_get_page (thread_current()->pagedir,pointer)==NULL){
	exit(-1);
    }


}

void
is_bad_buffer(const void *buffer, int size){
    //checking pointer is in virtual address space
    if (size<=0){return;}
    //null check
    if (buffer==NULL){
	exit(-1);
    }
    //finding page
    const uint8_t *start = pg_round_down(buffer);
    const uint8_t *end  = pg_round_down( (const uint8_t*) buffer + size - 1);

    size_t pg_number= (end-start)/PGSIZE + 1;
    //loop
    for (int i = 0 ; i< pg_number; i++){
	is_bad_pointer(start+i*PGSIZE);
    }

}

void
is_bad_string(const char *str){
    if (str==NULL){
	exit(-1);
    }

    for (const char *i=str; ;i++){
	is_bad_pointer(i);
	if (*i=='\0'){
	    return;
	}
    }

}


//halting
void
syscall_halt(){
    shutdown_power_off();
}

bool
syscall_create(const char *file,unsigned initial_size){
    ;
}

int
filesize(int fd){

    if (fd<2 || fd >127){
	    return -1;
    }

	struct file* file= thread_current()->file_table[fd];

	if (file==NULL){
	    return -1;
	}

	filesys_lock_acquire();

	off_t size = file_length(file);

	filesys_lock_release();


	if (size<0){
	    return -1;
	}

	return (int) size;
}



int syscall_open(const char *file){
    //Pointer validation
    is_bad_string(file);
    if (file[0]=='\0' || strlen(file)>NAME_MAX){
	return -1;
    }

    struct file **file_table= thread_current()->file_table;
    int fd=-1;
    //Find free space
    for (int i = 2; i<FILE_TABLE_SIZE; i++){
	if (file_table[i]==0){
	    fd=i;
	    break;
	}
    }

    //If fd_table is full
    if (fd==-1){
	return -1;
    }


    //Critical section
    filesys_lock_acquire();
    struct file* result = filesys_open(file);
    filesys_lock_release();
    if (result==NULL){
	return -1;
    }
    file_table[fd]=result;
    return fd;
}

void close (int fd){
    //Range check
    if (fd <2 || fd>127){
	return;
    }
    //Get the file from file table at fd index
    struct file* file = thread_current()->file_table[fd];
    //NULL chec
    if (file==NULL){
	return;
    }

    //Empty the file from the table
    thread_current()->file_table[fd]=NULL;


    //Critical section
    filesys_lock_acquire();

    file_close(file);

    filesys_lock_release();



    return;


}


bool syscall_remove(const char *file){
    //Pointer validation
    is_bad_string(file);
    if (file[0]=='\0' || strlen(file)>NAME_MAX){
	return false;
    }

    //Critical Section
    filesys_lock_acquire();
    bool success = filesys_remove(file);
    filesys_lock_release();

    return success;
}

int 
syscall_exec (const char *cmd_line) 
{
    is_bad_string (cmd_line); 
    return process_execute (cmd_line); 
}

void 
exit (int status) 
{
    struct thread *curr = thread_current (); 
    curr->exit_status = status;                     
    printf ("%s: exit(%d)\n", curr->name, status); 
    thread_exit (); 
}
