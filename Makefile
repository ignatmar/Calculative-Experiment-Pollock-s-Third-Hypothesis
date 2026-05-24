all:
	for f in *.c; do gcc $$f -o $${f%.c} -lm; done