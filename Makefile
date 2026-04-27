array:
	@cc src/main.c src/list_array_impl.c 	\
		 -o main 							\
		 -I include							\
		 -O2

linked:
	@cc src/main.c src/list_linked_list_impl.c 		\
		 -o main 									\
		 -I include									\
		 -O2

all: array

clean:
	@rm main