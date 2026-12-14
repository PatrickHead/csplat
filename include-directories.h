#ifndef CSPL_INCLUDE_DIRECTORIES_H
#define CSPL_INCLUDE_DIRECTORIES_H

typedef struct csplat_include_directories csplat_include_directories;

struct csplat_include_directories
{
  int n;
  char **dir;
};

csplat_include_directories *csplat_include_directories_new(void);
void csplat_include_directories_free(csplat_include_directories *ids);
void csplat_include_directories_add(csplat_include_directories *ids, char *d);

#endif // CSPL_INCLUDE_DIRECTORIES_H

