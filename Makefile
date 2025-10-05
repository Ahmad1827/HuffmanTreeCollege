build:
	gcc -o tema2 main.c

clean:
	rm -f tema2
	
check:
	./run_tests.sh