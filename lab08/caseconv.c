#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <unistd.h>

int main(int argc, char *argv[])
{

  // Verify Correct Number of Arguments
  if (argc != 3)
    {
      fprintf(stderr, "Usage: %s upper | lower filename\n", argv[0]);
      return 1;
    }

  // Verify Upper or lower
  if (strcmp(argv[1], "upper") != 0 && strcmp(argv[1], "lower") != 0)
    {
      fprintf(stderr, "Error: Invalid Conversion\n"); // If Both are True Invalid Error
      return 1;
    }

  // Open File (READ ONLY)
  int fd = open(argv[2], O_RDONLY);

  // Verify File Opened Successfully
  if (fd == -1)
    {
      perror("Could not Open File!");
      return 1; 
    }

  // File Size Data Structure
  struct stat fileInfo;

  if (fstat(fd, &fileInfo) == -1)
    {
      perror("Error getting File Size");
      close(fd);
      return 1;
    }

  // Check if File is Empty
  if (fileInfo.st_size == 0)
    {
      close(fd);                       // If empty Close file
      return 0;
    }

  // Print File Size from Buffer
  char *memfile = mmap(NULL, fileInfo.st_size, PROT_READ, MAP_PRIVATE, fd, 0);

  if (memfile == MAP_FAILED)                           // Verify Success
    {
      perror("Error Mapping File");
      close(fd);
      return 1;
    }

  // Loop Through Each Character
  for (int i = 0; i < fileInfo.st_size; i++)
    {
      unsigned char ch = (unsigned char)memfile[i];       // Get Current Character
      
  // Convert and Print New Characters
  if (strcmp(argv[1], "upper") == 0)
     { 
      printf("%c", toupper(ch));
     }
  else 
    {
      printf("%c", tolower(ch));
    }
  }

  // Release Mapped Memory
  if (munmap(memfile, fileInfo.st_size) == -1)
  {
    perror("Error Unmapping File");
    close(fd);
    return 1;
  }



  // Close File When Done
  close(fd);

return 0;


}
