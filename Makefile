contrasena.exe: contrasena.c analisis.c analisis.h cadenas.c cadenas.h filtradas.c filtradas.h
		gcc -Wall -Wextra -std=c17 -g contrasena.c cadenas.c analisis.c filtradas.c -o contrasena.exe -lm