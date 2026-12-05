#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "usrprog/pagedir.h"
#include "devices/shutdown.h"
#include "filesys/file.h"
#include "filesys/filesys.h"
static void syscall_handler (struct intr_frame *);
#define FILE_TABLE_SIZE 128
void
syscall_init (void) 
{
  intr_register_int (0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void
syscall_handler (struct intr_frame *f UNUSED) 
{
  printf ("system call!\n");
  thread_exit ();
}
<<<<<<< HEAD
=======


>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
void
is_bad_pointer4(const void *pointer){
	const uint8_t *last_byte= (const uint8_t*) pointer+3;
	is_bad_pointer(pointer);
	is_bad_pointer(last_byte);
<<<<<<< HEAD
}
=======
}	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0

void
is_bad_pointer(const void *pointer){
	//Null check
	if(pointer == NULL){
		exit(-1);
	}
<<<<<<< HEAD

	if(!is_user_vaddr(pointer)){
		exit(-1);
=======
	
	if(!is_user_vaddr(pointer)){
		exit(-1);	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
			}
//mapping check
	if(pagedir_get_page (thread_current()->pagedir,pointer)==NULL){
	exit(-1);
	}
<<<<<<< HEAD


}
=======
	

}	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0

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
<<<<<<< HEAD
	const uint8_t *end  = pg_round_down( (const uint8_t*) buffer + size - 1);

=======
	const uint8_t *end  = pg_round_down( (const uint8_t*) buffer + size - 1); 
	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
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
<<<<<<< HEAD

=======
	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
}
//halting
void
syscall_halt(){
	shutdown_power_off();
}
bool
syscall_create(const char *file,unsigned initial_size){
<<<<<<< HEAD
;
}

int
filesize(int fd){

if (fd<2 || fd >127){
	return -1;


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






=======
;	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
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
<<<<<<< HEAD


	//Critical section
	filesys_lock_acquire();
=======
	

	//Critical section
	filesys_lock_acquire();	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
	struct file* result = filesys_open(file);
	filesys_lock_release();
	if (result==NULL){
		return -1;
<<<<<<< HEAD
	}
=======
	}	
>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
	file_table[fd]=result;
	return fd;
}

<<<<<<< HEAD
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
=======

>>>>>>> 14d760c4991d507a04380123d01ffdaa7faeada0
