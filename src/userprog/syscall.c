#include "userprog/syscall.h"
#include "devices/input.h"
#include "devices/shutdown.h"
#include "filesys/file.h"
#include "filesys/filesys.h"
#include "filesys/off_t.h"
#include "threads/interrupt.h"
#include "threads/thread.h"
#include "threads/vaddr.h"
#include "userprog/pagedir.h"
#include "userprog/process.h"
#include <stdio.h>
#include <string.h>
#include <syscall-nr.h>
#include "lib/kernel/stdio.h"
static void syscall_handler(struct intr_frame *); 
void syscall_init(void) {
  intr_register_int(0x30, 3, INTR_ON, syscall_handler, "syscall");
}

static void syscall_handler(struct intr_frame *f) {
  uint32_t *esp = f->esp; // Get + check syscall number
  is_bad_pointer4(esp);

  switch (*esp) {
  case SYS_HALT:
    halt();
    break;
  case SYS_EXIT:
    is_bad_pointer4(esp + 1); // Make sure status address is good
    exit((int)esp[1]);
    break;
  case SYS_EXEC:
    is_bad_pointer4(esp + 1); // Make sure argument address is good
    f->eax = exec((const char *)esp[1]);
    break;
  case SYS_WAIT:
    is_bad_pointer4(esp + 1);
    f->eax = process_wait((tid_t)esp[1]);
    break;
  case SYS_CREATE: // Not done yet.
    is_bad_pointer4(esp + 1);
    is_bad_pointer4(esp + 2);
    f->eax = create((const char *)esp[1], (unsigned)esp[2]);
    break;
  case SYS_REMOVE:
    is_bad_pointer4(esp + 1);
    f->eax = remove((const char *)esp[1]);
    break;
  case SYS_OPEN:
    is_bad_pointer4(esp + 1);
    f->eax = open((const char *)esp[1]);
    break;
  case SYS_FILESIZE:
    is_bad_pointer4(esp + 1);
    f->eax = filesize((int)esp[1]);
    break;
  case SYS_READ: // Not done yet.
    is_bad_pointer4(esp + 1);
    is_bad_pointer4(esp + 2);
    is_bad_pointer4(esp + 3);
    f->eax = read((int)esp[1], (void *)esp[2], (unsigned)esp[3]);
    break;
  case SYS_WRITE: // Not done yet.
    is_bad_pointer4(esp + 1);
    is_bad_pointer4(esp + 2);
    is_bad_pointer4(esp + 3);
    f->eax = write((int)esp[1], (void *)esp[2], (unsigned)esp[3]);
    break;
  case SYS_SEEK: 
    is_bad_pointer4(esp + 1);
    is_bad_pointer4(esp + 2);
    seek((int)esp[1], (unsigned)esp[2]);
    break;
  case SYS_TELL: 
    is_bad_pointer4(esp + 1);
    f->eax = tell((int)esp[1]);
    break;
  case SYS_CLOSE:
    is_bad_pointer4(esp + 1);
    close((int)esp[1]);
    break;
  default: // Invalid syscall number
    exit(-1);
  }
}

void is_bad_pointer4(const void *pointer) {
  // Add 8*3=24 bits
  const uint8_t *last_byte = (const uint8_t *)pointer + 3;
  is_bad_pointer(pointer);
  is_bad_pointer(last_byte);
}

void is_bad_pointer(const void *pointer) {
  // Null check
  if (pointer == NULL) {
    exit(-1);
  }

  if (!is_user_vaddr(pointer)) {
    exit(-1);
  }
  // mapping check
  if (pagedir_get_page(thread_current()->pagedir, pointer) == NULL) {
    exit(-1);
  }
}

void is_bad_buffer(const void *buffer, unsigned size) {
  // checking pointer is in virtual address space
  if (size == 0) {
    return;
  }
  // null check
  if (buffer == NULL) {
    exit(-1);
  }

  // Check if buffer is overflowed

  const uint8_t *end = (const uint8_t *)buffer + size - 1;
  if (end < (const uint8_t *)buffer) {
    exit(-1);
  }

  // finding page
  const uint8_t *start = pg_round_down(buffer);
  end = pg_round_down((const void *)end);

  size_t pg_number = (end - start) / PGSIZE + 1;
  // loop
  for (size_t i = 0; i < pg_number; i++) {
    is_bad_pointer(start + i * PGSIZE);
  }
}

void is_bad_string(const char *str) {
  if (str == NULL) {
    exit(-1);
  }

  for (const char *i = str;; i++) {
    is_bad_pointer(i);
    if (*i == '\0') {
      return;
    }
  }
}

// halting
void halt() { shutdown_power_off(); }

bool create(const char *file, unsigned initial_size) {

  // Pointer validation
  is_bad_string(file);

  off_t size = (off_t)initial_size;

  if (size < 0) {
    return false;
  }

  filesys_lock_acquire();

  bool success = filesys_create(file, size);

  filesys_lock_release();

  return success;
}

int read(int fd, void *buffer, unsigned size) {
  // argument validation
  if (fd < 0 || fd == 1 || fd > 127) {
    return -1;
  }
  // Overflow check
  off_t size2 = (off_t)size;
  if (size2 < 0) {
    return -1;
  }

  if (size2 == 0) {
    return 0;
  }

  is_bad_buffer(buffer, size);

  // Case1: fd=0

  if (fd == 0) {

    // Cast buffer
    uint8_t *temp = buffer;

    for (unsigned i = 0; i < size; i++) {
      *temp = input_getc();
      temp++;
    }
    return (int)size;
  }

  struct file *file = thread_current()->file_table[fd];
  if (file == NULL) {
    return -1;
  }

  filesys_lock_acquire();
  int num = (int)file_read(file, buffer, size2);
  filesys_lock_release();

  return num;
}


int write(int fd,const void* buffer, unsigned size){
  // argument validation
  if (fd < 0 || fd == 0|| fd > 127) {
    return -1;
  }
  // Overflow check
  off_t size2 = (off_t)size;
  if (size2 < 0) {
    return -1;
  }

  if (size2 == 0) {
    return 0;
  }

  is_bad_buffer(buffer, size);



 //case fd =1

 
 if (fd==1){
	putbuf((const char*) buffer, (size_t) size);
 	return (int) size;	
 } 

 
  struct file *file = thread_current()->file_table[fd];
  if (file == NULL) {
    return -1;
  }
//Normal write


  filesys_lock_acquire();
  int num = (int)file_write(file, buffer, size2);
  filesys_lock_release();

  return num;
}

 
 



int filesize(int fd) {

  if (fd < 2 || fd > 127) {
    return -1;
  }

  struct file *file = thread_current()->file_table[fd];

  if (file == NULL) {
    return -1;
  }

  filesys_lock_acquire();

  off_t size = file_length(file);

  filesys_lock_release();

  if (size < 0) {
    return -1;
  }

  return (int)size;
}

int open(const char *file) {
  // Pointer validation
  is_bad_string(file);
  if (file[0] == '\0' || strlen(file) > NAME_MAX) {
    return -1;
  }

  struct file **file_table = thread_current()->file_table;
  int fd = -1;
  // Find free space
  for (int i = 2; i < FILE_TABLE_SIZE; i++) {
    if (file_table[i] == 0) {
      fd = i;
      break;
    }
  }

  // If fd_table is full
  if (fd == -1) {
    return -1;
  }

  // Critical section
  filesys_lock_acquire();
  struct file *result = filesys_open(file);
  filesys_lock_release();
  if (result == NULL) {
    return -1;
  }
  file_table[fd] = result;
  return fd;
}

void close(int fd) {
  // Range check
  if (fd < 2 || fd > 127) {
    return;
  }
  // Get the file from file table at fd index
  struct file *file = thread_current()->file_table[fd];
  // NULL chec
  if (file == NULL) {
    return;
  }

  // Empty the file from the table
  thread_current()->file_table[fd] = NULL;

  // Critical section
  filesys_lock_acquire();

  file_close(file);

  filesys_lock_release();

  return;
}

bool remove(const char *file) {
  // Pointer validation
  is_bad_string(file);
  if (file[0] == '\0' || strlen(file) > NAME_MAX) {
    return false;
  }

  // Critical Section
  filesys_lock_acquire();
  bool success = filesys_remove(file);
  filesys_lock_release();

  return success;
}

int exec(const char *cmd_line) {
  is_bad_string(cmd_line);
  return process_execute(cmd_line);
}

void exit(int status) {
  struct thread *curr = thread_current();
  curr->exit_status = status;
  //store before gone wait related
  curr->wDetail->status= status;
  printf("%s: exit(%d)\n", curr->name, status);
  thread_exit();
}

void seek(int fd, unsigned position) {
    if (fd < 2 || fd > 127) {
        return; 
    } 

    struct file *file = thread_current()->file_table[fd]; 
    if (file == NULL) {
        return; 
    } 

    off_t pos = (off_t) position; 
    if (pos < 0) {      // seek past EOF is ok.
        return; 
    } 

    filesys_lock_acquire(); 
    file_seek(file, pos); 
    filesys_lock_release(); 
}

unsigned tell(int fd) {
    if (fd < 2 || fd > 127) {
        return UINT32_MAX; // Doesn't specify return value on bad fd. Just return unsigned max. 
    } 

    struct file *file = thread_current()->file_table[fd]; 
    if (file == NULL) {
        return UINT32_MAX;
    }

    filesys_lock_acquire(); 
    off_t pos = file_tell(file); 
    filesys_lock_release(); 

    return (unsigned) pos; 
}
