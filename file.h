#ifndef CSPL_FILE_H
#define CSPL_FILE_H

typedef struct csplat_file csplat_file;

struct csplat_file
{
  char *path;
};

csplat_file *csplat_file_new(void);
void csplat_file_free(csplat_file *f);

#endif // CSPL_FILE_H
