CC = gcc
#CFLAGS = -Wall -g0 -O3
CFLAGS = -Wall -g -O0

LIB_MODULES = cspl-strapp.o \
              cspl-mkdir_p.o \
							cspl-declaration-type.o \
              cspl-include-type.o \
              cspl-source-type.o \
              cspl-include-directories.o \
              cspl-file.o \
              cspl-files.o \
              cspl-include.o \
              cspl-includes.o \
              cspl-enumeration.o \
              cspl-enumerations.o \
              cspl-enum.o \
              cspl-array.o \
              cspl-arrays.o \
              cspl-member.o \
              cspl-members.o \
              cspl-union.o \
              cspl-struct.o \
              cspl-declaration.o \
              cspl-declarations.o \
              cspl-project.o \
              cspl-indent.o \
              cspl-parse.o \
              cspl-dump.o \
              cspl-annotation-type.o \
              cspl-license-type.o \
              cspl-options.o \
              cspl-header.o \
							cspl-generate.o \
							cspl-gen-declaration.o \
							cspl-gen-declaration-enum.o \
							cspl-gen-declaration-union.o \
							cspl-gen-declaration-struct.o \
							cspl-gen-makefile.o \
							cspl-gen-vector.o \
							cspl-gen-list.o \
							cspl-gen-avl.o \
							cspl-gen-dump.o \
							cspl-gen-xml.o \
							cspl-gen-json.o \
							cspl-gen-tests.o \
							cspl-license.o \
							cspl-copyright.o \
							cspl-comment.o \
							cspl-comment-suspense.o

all: csplat $(LIB_MODULES)

cspl-mkdir_p.h:

cspl-mkdir_p.o: cspl-mkdir_p.c cspl-mkdir_p.h

cspl-strapp.h:

cspl-strapp.o: cspl-strapp.c cspl-strapp.h

cspl-declaration-type.h:

cspl-declaration-type.o: cspl-declaration-type.c cspl-declaration-type.h

cspl-include-type.h:

cspl-include-type.o: cspl-include-type.c cspl-include-type.h

cspl-source-type.h:

cspl-source-type.o: cspl-source-type.c cspl-source-type.h

cspl-include-directories.h:

cspl-include-directories.o: cspl-include-directories.c cspl-include-directories.h

cspl-file.h:

cspl-file.o: cspl-file.c cspl-file.h

cspl-files.h: cspl-file.h

cspl-files.o: cspl-files.c cspl-files.h

cspl-include.h:

cspl-include.o: cspl-include.c cspl-include.h

cspl-includes.h: cspl-include.h

cspl-includes.o: cspl-includes.c cspl-includes.h

cspl-enumeration.h: cspl-comment.h

cspl-enumeration.o: cspl-enumeration.c cspl-enumeration.h

cspl-enumerations.h: cspl-enumeration.h

cspl-enumerations.o: cspl-enumerations.c cspl-enumerations.h

cspl-enum.h: cspl-comment.h cspl-enumerations.h

cspl-enum.o: cspl-enum.c cspl-enum.h

cspl-array.h:

cspl-array.o: cspl-array.c cspl-array.h

cspl-arrays.h: cspl-array.h

cspl-arrays.o: cspl-arrays.c cspl-arrays.h

cspl-member.h: cspl-source-type.h cspl-arrays.h cspl-comment.h

cspl-member.o: cspl-member.c cspl-member.h cspl-declaration.h

cspl-members.h: cspl-member.h

cspl-members.o: cspl-members.c cspl-members.h

cspl-union.h: cspl-comment.h cspl-members.h cspl-includes.h

cspl-union.o: cspl-union.c cspl-union.h

cspl-struct.h: cspl-comment.h cspl-members.h cspl-includes.h

cspl-struct.o: cspl-struct.c cspl-struct.h

cspl-declaration.h: cspl-declaration-type.h cspl-enum.h cspl-union.h cspl-struct.h

cspl-declaration.o: cspl-declaration.c \
                    cspl-declaration.h \
                    cspl-gen-declaration-enum.h \
                    cspl-gen-declaration-union.h \
                    cspl-gen-declaration-struct.h

cspl-declarations.h: cspl-declaration.h

cspl-declarations.o: cspl-declarations.c cspl-declarations.h

cspl-project.h: cspl-options.h \
								cspl-include-directories.h \
                cspl-files.h \
                cspl-includes.h \
                cspl-declarations.h

cspl-project.o: cspl-project.c cspl-project.h

cspl-indent.h:

cspl-indent.o: cspl-indent.c cspl-indent.h

cspl-project.h:

cspl-project.o: cspl-project.c cspl-project.h

cspl-annotation-type.h:

cspl-annotation-type.o: cspl-annotation-type.c cspl-annotation-type.h

cspl-license-type.h:

cspl-license-type.o: cspl-license-type.c cspl-license-type.h

cspl-options.h: cspl-annotation-type.h cspl-include-directories.h

cspl-options.o: cspl-options.c cspl-options.h

cspl-dump.h:

cspl-dump.o: cspl-dump.c cspl-dump.h

cspl-xml.h:

cspl-xml.o: cspl-xml.c cspl-xml.h

cspl-json.h:

cspl-json.o: cspl-json.c cspl-json.h

cspl-tests.h:

cspl-tests.o: cspl-tests.c cspl-tests.h

cspl-parse.h: cspl-source-type.h cspl-include-type.h cspl-declaration-type.h cspl-include-directories.h cspl-file.h cspl-files.h cspl-include.h cspl-includes.h cspl-enumeration.h cspl-enumerations.h cspl-enum.h cspl-array.h cspl-arrays.h cspl-member.h cspl-members.h cspl-union.h cspl-struct.h cspl-declaration.h cspl-declarations.h cspl-project.h cspl-strapp.h cspl-comment-suspense.h

cspl-parse.o: cspl-parse.c cspl-parse.h

cspl-header.h: cspl-project.h

cspl-header.o: cspl-header.c cspl-header.h

cspl-generate.h: cspl-project.h \
								 cspl-gen-avl.h \
								 cspl-gen-declaration-enum.h \
								 cspl-gen-declaration-union.h \
								 cspl-gen-declaration-struct.h \
								 cspl-gen-declaration.h \
								 cspl-gen-dump.h \
								 cspl-gen-list.h \
								 cspl-gen-makefile.h \
								 cspl-gen-vector.h

cspl-generate.o: cspl-generate.c cspl-generate.h cspl-mkdir_p.h

cspl-gen-declaration.h: cspl-gen-declaration-enum.h \
                        cspl-gen-declaration-union.h \
                        cspl-gen-declaration-struct.h 

cspl-gen-declaration.o: cspl-gen-declaration.c \
												cspl-project.h \
												cspl-gen-declaration.h

cspl-gen-declaration-enum.h: cspl-project.h cspl-enum.h

cspl-gen-declaration-enum.o: cspl-gen-declaration-enum.c \
														 cspl-gen-declaration-enum.h \
                             config.h

cspl-gen-declaration-union.h: cspl-project.h cspl-union.h

cspl-gen-declaration-union.o: cspl-gen-declaration-union.c \
															cspl-gen-declaration-union.h \
                              config.h

cspl-gen-declaration-struct.h: cspl-project.h cspl-struct.h

cspl-gen-declaration-struct.o: cspl-gen-declaration-struct.c \
															 cspl-gen-declaration-struct.h \
                               config.h

cspl-gen-makefile.h:

cspl-gen-makefile.o: cspl-gen-makefile.c cspl-gen-makefile.h

cspl-gen-vector.h:

cspl-gen-vector.o: cspl-gen-vector.c cspl-gen-vector.h

cspl-gen-list.h:

cspl-gen-list.o: cspl-gen-list.c cspl-gen-list.h

cspl-gen-avl.h:

cspl-gen-avl.o: cspl-gen-avl.c cspl-gen-avl.h

cspl-gen-dump.h:

cspl-gen-dump.o: cspl-gen-dump.c cspl-gen-dump.h

cspl-license.h:

cspl-license.o: cspl-license.c cspl-license.h

cspl-copyright.h:

cspl-copyright.o: cspl-copyright.c cspl-copyright.h

cspl-comment.h: cspl-annotation-type.h

cspl-comment.o: cspl-comment.c cspl-comment.h cspl-strapp.h

cspl-comment-suspense.h: cspl-comment.h

cspl-comment-suspense.o: cspl-comment-suspense.c cspl-comment-suspense.h

csplat.o: csplat.c cspl-parse.h cspl-dump.h

csplat: csplat.o $(LIB_MODULES)

clean:
	@rm -f csplat
	@rm -f *.o
	@rm -rf test
	@rm -rf example

tar: ../csplat.txz

../csplat.txz: clean
	@rm -f ../csplat.txz.gpg
	@(cd ..; tar cJf csplat.txz csplat)

gpg: tar
	@(cd ..; gpg --yes --batch --passphrase "pw" -co csplat.txz.gpg csplat.txz)

code-stats:
	@echo -n " total lines of source code: "; wc -l *.[ch] | tail -1 | sed -e 's/ total//' -e 's/^  *//'
	@echo -n "actual lines of source code: "; (gcc -w -fpreprocessed -dD -E *.[ch] | sed -e '/^$$/d' -e '/^# [0-9]/d' | wc -l)

test: test-dump

test-dump: csplat
	./csplat -d -I subdir test.decl

test-gen: csplat
	@rm -rf test
	./csplat -c "2026 Mi Messef Andi" -l gplv3 -C -a doxygen -g vector,list,avl,xml,json,dump,makefile -I subdir test.decl

example-gen: csplat
	@rm -rf example
	./csplat -l none -a none example.decl

valgrind-dump: csplat
	@echo testing csplat with dump only option
	@valgrind -q -s --leak-check=full --track-origins=yes ./csplat -d -I subdir test.decl > /dev/null

valgrind-gen: csplat
	@echo testing csplat with code generation
	@valgrind -q -s --leak-check=full --track-origins=yes ./csplat -I subdir test.decl > /dev/null

valgrind: valgrind-dump valgrind-gen

gdb: csplat
	gdb --args ./csplat -c "2026 Mi Messef Andi" -l gplv3 -C -a doxygen -g vector,list,avl,xml,json,dump,makefile -I subdir test.decl

