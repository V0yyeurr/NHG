#include <stdlib.h>
#include <stdio.h>
#include <assert.h>
#include <string.h>

typedef enum {
	ERR,
	STR,
	NUM,
	OP,
	ID,
	KEY
} Type;

typedef struct Token{
	char *src;
	struct Token *next;
	Type type;
	int line;
} Token;

typedef struct {
	Token* head;
	Token* tail;
} Stack;

const char keywords[][100] = {"nadia",
		     "hernandez",
		     "galindo",
		     "int",
		     "float"};

Token* create_token();
Stack* create_stack();
void push_token(Stack *s, Token *t);
Token* pop_token(Stack *s);
Token* tokenize_word(char* wrd);
Stack* tokenize_next(FILE* file);
int is_keyword(char* src);

void print_node(Token *t) {
	printf("token:%p\nnext:%p\ntype:%i\nsrc:%s\n", t, t->next, t->type, t->src);
	return;
}

void print_stack(Stack *s) {
	Token *aux = s->head;
	while(aux) {
		print_node(aux);
		printf("\n");
		aux = aux->next;
	}
	return;
}
	
int main() {
	// test cases
	Token* t = tokenize_word("nadia");
	Token* t2 = tokenize_word("hernandez");
	Token* t3 = tokenize_word("galinx");
	Token* t4 = tokenize_word("int");
	Stack* s =  create_stack();
	push_token(s, t);
	push_token(s, t2);
	push_token(s, t3);
	push_token(s, t4);
	print_stack(s);
	return 0;
}

Token* create_token() {
	Token *t;
	t = (Token*)malloc(sizeof(Token));
	t->src = NULL;
	t->next = NULL;
	t->type = ERR;
	t->line = 0;
	return t;
}

Stack* create_stack() {
	Stack *s;
	s = (Stack*)malloc(sizeof(Stack));
	s->head = NULL;
	s->tail = s->head;
	return s;
}

void push_token(Stack *s, Token *t) {
	if(!s || !t) return;
	if(s->head == NULL) {
		s->head = t;
		s->tail = s->head;
	} else {
		s->tail->next = t;
		s->tail = s->tail->next;
	}
	return;
}

Token* pop_token(Stack* s) {
	if(!s || !s->head) return NULL;
	Token* t;
	t = s->head;
	s->head = s->head->next;
	return t;
}

//TODO: insert all cases
Token* tokenize_word(char* wrd) {
	if(!wrd) return NULL;
	if(is_keyword(wrd)) {
		Token *t = create_token();
		t->type = ID;
		t->src = wrd; //probably this line is a mistake but it looks like it works
		return t;
	} else {
		Token *t = create_token();
		t->type = ERR;
		t->src = wrd;
		return t;
	}
}

//TODO: tokenize a file and returns the entire stack of tokens
Stack* tokenize_next(FILE* file) {
	assert(0 && "not implemented yet");
	return NULL;
}

int is_keyword(char* src) {
	for(int i = 0; i < sizeof(keywords)/sizeof(keywords[i]); i++) {
		if(!strcmp(src, keywords[i])) return 1;
	} 
	return 0;
}
