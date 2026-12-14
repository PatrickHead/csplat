CC = gcc
#CFLAGS = -Wall -g0 -O3
CFLAGS = -Wall -g -O0

LIB_MODULES = strapp.o \
              mkdir_p.o \
							declaration-type.o \
              include-type.o \
              source-type.o \
              include-directories.o \
              file.o \
              files.o \
              include.o \
              includes.o \
              enumeration.o \
              enumerations.o \
              enum.o \
              array.o \
              arrays.o \
              member.o \
              members.o \
              union.o \
              struct.o \
              declaration.o \
              declarations.o \
              project.o \
              indent.o \
              parse.o \
              dump.o \
              annotation-type.o \
              license-type.o \
              options.o \
              header.o \
							generate.o \
							gen-declaration.o \
							gen-declaration-enum.o \
							gen-declaration-union.o \
							gen-declaration-struct.o \
							gen-makefile.o \
							gen-vector.o \
							gen-list.o \
							gen-avl.o \
							gen-dump.o \
							gen-xml.o \
							gen-json.o \
							gen-tests.o \
							license.o \
							copyright.o \
							comment.o \
							comment-suspense.o

all: csplat $(LIB_MODULES)

mkdir_p.h:

mkdir_p.o: mkdir_p.c mkdir_p.h

strapp.h:

strapp.o: strapp.c strapp.h

declaration-type.h:

declaration-type.o: declaration-type.c declaration-type.h

include-type.h:

include-type.o: include-type.c include-type.h

source-type.h:

source-type.o: source-type.c source-type.h

include-directories.h:

include-directories.o: include-directories.c include-directories.h

file.h:

file.o: file.c file.h

files.h: file.h

files.o: files.c files.h

include.h:

include.o: include.c include.h

includes.h: include.h

includes.o: includes.c includes.h

enumeration.h: comment.h

enumeration.o: enumeration.c enumeration.h

enumerations.h: enumeration.h

enumerations.o: enumerations.c enumerations.h

enum.h: comment.h enumerations.h

enum.o: enum.c enum.h

array.h:

array.o: array.c array.h

arrays.h: array.h

arrays.o: arrays.c arrays.h

member.h: source-type.h arrays.h comment.h

member.o: member.c member.h declaration.h

members.h: member.h

members.o: members.c members.h

union.h: comment.h members.h includes.h

union.o: union.c union.h

struct.h: comment.h members.h includes.h

struct.o: struct.c struct.h

declaration.h: declaration-type.h enum.h union.h struct.h

declaration.o: declaration.c \
                    declaration.h \
                    gen-declaration-enum.h \
                    gen-declaration-union.h \
                    gen-declaration-struct.h

declarations.h: declaration.h

declarations.o: declarations.c declarations.h

project.h: options.h \
								include-directories.h \
                files.h \
                includes.h \
                declarations.h

project.o: project.c project.h

indent.h:

indent.o: indent.c indent.h

project.h:

project.o: project.c project.h

annotation-type.h:

annotation-type.o: annotation-type.c annotation-type.h

license-type.h:

license-type.o: license-type.c license-type.h

options.h: annotation-type.h include-directories.h

options.o: options.c options.h

dump.h:

dump.o: dump.c dump.h

xml.h:

xml.o: xml.c xml.h

json.h:

json.o: json.c json.h

tests.h:

tests.o: tests.c tests.h

parse.h: source-type.h include-type.h declaration-type.h include-directories.h file.h files.h include.h includes.h enumeration.h enumerations.h enum.h array.h arrays.h member.h members.h union.h struct.h declaration.h declarations.h project.h strapp.h comment-suspense.h

parse.o: parse.c parse.h

header.h: project.h

header.o: header.c header.h

generate.h: project.h \
								 gen-avl.h \
								 gen-declaration-enum.h \
								 gen-declaration-union.h \
								 gen-declaration-struct.h \
								 gen-declaration.h \
								 gen-dump.h \
								 gen-list.h \
								 gen-makefile.h \
								 gen-vector.h

generate.o: generate.c generate.h mkdir_p.h

gen-declaration.h: gen-declaration-enum.h \
                        gen-declaration-union.h \
                        gen-declaration-struct.h 

gen-declaration.o: gen-declaration.c \
												project.h \
												gen-declaration.h

gen-declaration-enum.h: project.h enum.h

gen-declaration-enum.o: gen-declaration-enum.c \
														 gen-declaration-enum.h \
                             config.h

gen-declaration-union.h: project.h union.h

gen-declaration-union.o: gen-declaration-union.c \
															gen-declaration-union.h \
                              config.h

gen-declaration-struct.h: project.h struct.h

gen-declaration-struct.o: gen-declaration-struct.c \
															 gen-declaration-struct.h \
                               config.h

gen-makefile.h:

gen-makefile.o: gen-makefile.c gen-makefile.h

gen-vector.h:

gen-vector.o: gen-vector.c gen-vector.h

gen-list.h:

gen-list.o: gen-list.c gen-list.h

gen-avl.h:

gen-avl.o: gen-avl.c gen-avl.h

gen-dump.h:

gen-dump.o: gen-dump.c gen-dump.h

license.h:

license.o: license.c license.h

copyright.h:

copyright.o: copyright.c copyright.h

comment.h: annotation-type.h

comment.o: comment.c comment.h strapp.h

comment-suspense.h: comment.h

comment-suspense.o: comment-suspense.c comment-suspense.h

csplat.o: csplat.c parse.h dump.h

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

