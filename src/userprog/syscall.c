#include "userprog/syscall.h"
#include <stdio.h>
#include <syscall-nr.h>
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "usrprog/pagedir.h"
static void syscall_handler (struct intr_frame *);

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
