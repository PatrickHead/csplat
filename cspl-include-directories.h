#ifndef CSPL_INCLUDE_DIRECTORIES_H
#define CSPL_INCLUDE_DIRECTORIES_H

typedef struct cspl_include_directories cspl_include_directories;

struct cspl_include_directories
{
  int n;
  char **dir;
};

cspl_include_directories *cspl_include_directories_new(void);
void cspl_include_directories_free(cspl_include_directories *ids);
void cspl_include_directories_add(cspl_include_directories *ids, char *d);

#endif // CSPL_INCLUDE_DIRECTORIES_H

