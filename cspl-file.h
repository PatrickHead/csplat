#ifndef CSPL_FILE_H
#define CSPL_FILE_H

typedef struct cspl_file cspl_file;

struct cspl_file
{
  char *path;
};

cspl_file *cspl_file_new(void);
void cspl_file_free(cspl_file *f);

#endif // CSPL_FILE_H
