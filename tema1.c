//BĂRAN Denis-Constantin - 312
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//================================ 1.STRUCTURI ================================
struct page {
	int id;
	char url[50];
	char *description;
};

//------------------------- implementarea pentru stive ------------------------
struct stack {
	struct page *page;
	struct stack *next;
};

struct tab {
	int id;
	struct page *current_page;
	struct stack *backward_stack;
	struct stack *forward_stack;
};

//------------------------- implementare pentru liste -------------------------
struct tabs_list {
	struct tab *tab;
	struct tabs_list *next, *prev;
};

struct browser {
	struct tabs_list *list;
	struct tab *current;
};

//================================= 2.FUNCTII =================================
//--------------------------- functii predefinite -----------------------------

// functie care copiaza, in memorie, continutul a 2 siruri de caractere
// similara cu strncpy si memcpy similara
void *my_memcpy(void *dest, const void *src, size_t n)
{
	if (src < dest && dest < src + n) {
		for (int i = n - 1; i >= 0; i--)
			*((char *)dest + i) = *((char *)src + i);
	} else {
		for (size_t i = 0; i < n; i++)
			*((char *)dest + i) = *((char *)src + i);
	}
	return dest;
}

//--------------------------- functii pentru pagini ---------------------------

// functie care returneazaa o pagina cu credidentialele initiale
struct page *default_page(void)
{
	struct page *page = calloc(1, sizeof(struct page));
	page->id = 0;
	my_memcpy(page->url, "https://acs.pub.ro/", 20);
	page->description = calloc(1, 17);
	my_memcpy(page->description, "Computer Science",
			  strlen("Computer Science") + 1);
	return page;
}

// functie care returneaza copia unei pagini, care contine aceleasi date
struct page *copy_page(struct page *page1)
{
	struct page *page2 = calloc(1, sizeof(struct page));
	page2->id = page1->id;
	my_memcpy(page2->url, page1->url, strlen(page1->url) + 1);
	page2->description = calloc(1, strlen(page1->description) + 1);
	my_memcpy(page2->description,
			  page1->description, strlen(page1->description) + 1);
	return page2;
}

// functie care elibereaza memoria pentru o pagina intreaga
void free_page(struct page *page)
{
	if (page) {
		if (page->description)
			free(page->description);
		free(page);
	}
}

struct tabs_list *find_page(struct tabs_list *list, int id)
{
	struct tabs_list *aux = list->next;
	while (aux != list) {
		if (aux->tab->current_page->id == id)
			return aux;
		aux = aux->next;
	}
	return NULL;
}

//---------------------------- functii pentru stive ---------------------------

// functie pentru inserarea unui element intr-o stiva
struct stack *push(struct stack *stack, struct page *page)
{
	struct stack *aux = calloc(1, sizeof(struct stack));
	aux->page = page;
	aux->next = stack;
	return aux;
}

// functie pentru stergerea unui element dintr-o stiva
struct stack *pop(struct stack *stack)
{
	if (!stack)
		return NULL;
	struct stack *aux = stack;
	stack = stack->next;
	free_page(aux->page);
	free(aux);
	return stack;
}

// afisarea url-urilor din paginile de pe stive
void print_stack(struct stack *stack, FILE *file_out)
{
	while (stack) {
		fprintf(file_out, "%s\n", stack->page->url);
		stack = stack->next;
	}
}

// eliberarea unei stive
void free_stack(struct stack *stack)
{
	while (stack)
		stack = pop(stack);
}

void print_stack_reverse(struct stack *stack, FILE *file_out)
{
	struct stack *aux = NULL;
	while (stack) {
		aux = push(aux, copy_page(stack->page));
		stack = stack->next;
	}
	print_stack(aux, file_out);
	free_stack(aux);
}

// -------------------------- functii pentru tab-uri --------------------------

// elibereaza memoria pentru un tab si toate campurile sale
void free_tab(struct tab *tab)
{
	if (tab) {
		free_page(tab->current_page);
		if (tab->backward_stack)
			free_stack(tab->backward_stack);
		if (tab->forward_stack)
			free_stack(tab->forward_stack);
		free(tab);
	}
}

// cauta nodul care contine tab-ul curent din lista circulara (se porneste de la
// santinela
struct tabs_list *get_current_tab(struct browser *b)
{
	struct tabs_list *aux = b->list->next;
	while (aux != b->list) {
		if (aux->tab && aux->tab->id == b->current->id)
			return aux;
		aux = aux->next;
	}
	return NULL;
}

// cauta in lista, tab-ul cu id-ul specificat
// returneaza null in cazul in care nu se gaseste un astfel de tab
struct tabs_list *get_tab_by_id(struct tabs_list *list, int id)
{
	struct tabs_list *aux = list->next;
	while (aux != list) {
		if (aux->tab && aux->tab->id == id)
			return aux;
		aux = aux->next;
	}
	return NULL;
}

// functie pentru initializarea stivelor unui tab
void init_for_back_stacks(struct tab *tab)
{
	tab->backward_stack = NULL;
	tab->forward_stack = NULL;
}

// --------------------------- functii pentru liste ---------------------------

// Initializeazea o lista cu santinela si cu un nod 0, default, care contine
// datele necesare.
struct tabs_list *init_list(void)
{
	// Creeaza santinela
	struct tabs_list *dummy = calloc(1, sizeof(struct tabs_list));
	dummy->tab = NULL;
	dummy->next = dummy;
	dummy->prev = dummy;

	// Creeaza nodul (tab-ul) default cu pagina implicit si id-ul 0
	struct tabs_list *initial_tab = calloc(1, sizeof(struct tabs_list));
	initial_tab->tab = calloc(1, sizeof(struct tab));
	initial_tab->tab->id = 0;
	initial_tab->tab->current_page = default_page();
	init_for_back_stacks(initial_tab->tab);

	// Punem nodul default in lista
	initial_tab->next = dummy;
	initial_tab->prev = dummy;
	dummy->next = initial_tab;
	dummy->prev = initial_tab;
	return dummy;
}

// Inserarea un nou tab (nod) in lista
void ins_list(struct tabs_list *list, struct tab *t)
{
	struct tabs_list *new = calloc(1, sizeof(struct tabs_list));
	new->tab = calloc(1, sizeof(struct tab));
	new->tab->id = t->id;
	new->tab->current_page = copy_page(t->current_page);
	init_for_back_stacks(new->tab);

	new->next = list;
	new->prev = list->prev;
	list->prev->next = new;
	list->prev = new;
}

// Stergerea unui tab din lista si eliberarea memoriei pentru acesta
// se trateaza cazul special, nu se sterge niciodata tab ul 0
void elim(struct tabs_list *elem)
{
	if (elem->tab && elem->tab->id == 0)
		return;
	elem->prev->next = elem->next;
	elem->next->prev = elem->prev;
	free_tab(elem->tab);
	free(elem);
}

// eliberarea memoriei pentru lista, camp cu camp
void free_list(struct tabs_list *list)
{
	if (!list)
		return;
	struct tabs_list *current = list->next;
	while (current != list) {
		struct tabs_list *aux = current;
		current = current->next;
		free_tab(aux->tab);
		free(aux);
	}
	free(list);
}

//================================= 3.CERINTE ================================

// 1) NEW_TAB: insereaza in lista de tab-uri a browser-ului un nou tab
// cu id unic, si il initializam cu credidentialele necesare.
// tab ul curent al browser ului devine noul tab inserat
void new_tab(struct browser *b, int *index)
{
	struct tab *tab = calloc(1, sizeof(struct tab));
	tab->id = *index + 1;
	tab->current_page = default_page();
	init_for_back_stacks(tab);

	ins_list(b->list, tab);
	b->current = b->list->prev->tab;
	free_tab(tab);
	++(*index);
}

// 2) CLOSE: stergem ultimul tab din lista de tab uri
// tratam cazurile in care se incearca inchiderea tab ului 0
void close(struct browser *b, FILE *file_out)
{
	// tab ul zero nu poate fi inchis
	if (b->current->id == 0) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}

	struct tabs_list *aux = get_current_tab(b);
	// daca nu s-a gasit tab-ul
	if (!aux) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}

	if (aux->prev == b->list)
		b->current = aux->next->tab;
	else
		b->current = aux->prev->tab;

	elim(aux);
}

// 3) OPEN_TAB: seteaza tab ul curent la tab ul cu id ul specificat
// daca nu se gaseste se afiseaza mesajul corespunzator
void open(struct browser *b, int id, FILE *file_out)
{
	struct tabs_list *aux = get_tab_by_id(b->list, id);
	if (!aux) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}
	b->current = aux->tab;
}

// 4.NEXT: se gaseste tab ul curent si il setam la urmatorul
// tab din lista, avem grija sa sarim peste santinela
void next(struct browser *b)
{
	struct tabs_list *aux = get_current_tab(b);
	// trecem la tab ul urmator
	aux = aux->next;
	// daca ajungem la santinela sarim peste ea
	if (aux == b->list)
		aux = aux->next;
	b->current = aux->tab;
}

// 5.PREV: se gaseste tab ul curent si il setam la tab -ul anterior
// din lista, avem grija sa trecem peste santinela
void prev(struct browser *b)
{
	struct tabs_list *aux = get_current_tab(b);
	// trecem la nodul anterior
	aux = aux->prev;
	// daca ajungem la santinela sarim peste ea
	if (aux == b->list)
		aux = aux->prev;
	b->current = aux->tab;
}

// 6.PAGE: Functia cauta o pagina cu id-ul specificat in lista de tab-uri
// Vom pune pagina anterioare a browserului curent in stiva backward
// si vom elibera stiva forward
void page(struct browser *b, int id, struct tabs_list *aux, FILE *file_out)
{
	struct tabs_list *current = find_page(aux, id);
	if (!current) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}

	b->current->backward_stack =
		push(b->current->backward_stack, copy_page(b->current->current_page));

	free_page(b->current->current_page);
	b->current->current_page = copy_page(current->tab->current_page);
	if (b->current->forward_stack) {
		free_stack(b->current->forward_stack);
		b->current->forward_stack = NULL;
	}
}

// 7.BACKWARD: tab ul curent din browser preia din stiva backward pagina
// anterioara si o seteaza ca pagina curenta apoi o stergem din stiva backward
void backward(struct browser *b, FILE *file_out)
{
	if (!b->current->backward_stack) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}
	struct page *old_page = b->current->current_page;
	b->current->forward_stack =
		push(b->current->forward_stack, copy_page(b->current->current_page));

	b->current->current_page = copy_page(b->current->backward_stack->page);
	free_page(old_page);
	b->current->backward_stack = pop(b->current->backward_stack);
}

// 8.FORWARD: tab ul curent din browser preia din stiva forward pagina
// urmatoare si o seteaza ca pagina curenta apoi o stergem de pe stiva forward
void forward(struct browser *b, FILE *file_out)
{
	if (!b->current->forward_stack) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}
	struct page *old_page = b->current->current_page;
	b->current->backward_stack =
		push(b->current->backward_stack, copy_page(b->current->current_page));

	b->current->current_page = copy_page(b->current->forward_stack->page);
	free_page(old_page);
	b->current->forward_stack = pop(b->current->forward_stack);
}

// 9.PRINT afiseaza circular de la nodul curent, id-urile tab urilor
// avem grija sa trecem peste santinela
// la final afisam descrierea tab ului curent
void print(struct browser *b, FILE *file_out)
{
	struct tabs_list *list = get_current_tab(b);
	if (!list)
		return;
	struct tabs_list *aux = list;
	while (1) {
		fprintf(file_out, "%d ", aux->tab->id);
		aux = aux->next;

		// Sarim peste santinela
		if (aux == b->list)
			aux = aux->next;
		// Cand revenim la punctul de start, iesim din loop
		if (aux == list)
			break;
	}
	fprintf(file_out, "\n");

	if (b->current->current_page)
		fprintf(file_out, "%s\n", b->current->current_page->description);
}

// 10. PRINT_HISTORY, cautam in lista tab ul cu id ul specificat,avem grija sa
// sarim peste santinela, apoi afisam url-urile din stivele backward si forward
// conform logicii, continutul stivei forward se afiseaza invers
void print_history(struct browser *b, int id, FILE *file_out)
{
	struct tabs_list *aux = get_tab_by_id(b->list, id);
	if (!aux) {
		fprintf(file_out, "403 Forbidden\n");
		return;
	}

	print_stack_reverse(aux->tab->forward_stack, file_out);
	fprintf(file_out, "%s\n", aux->tab->current_page->url);
	print_stack(aux->tab->backward_stack, file_out);
}

//================================== 4.MAIN ===================================
//--------------------------- functii pentru citire ---------------------------

// preluam id-ul/numarul de la inceputul unui sir de caractere
int get_id(char *s)
{
	int i = 0, number = 0;
	while (isdigit(s[i]))
		number = number * 10 + (s[i++] - '0');
	return number;
}

// cititim datele pentru o pagina, id, url si descriere
// alocam pentru descriere "atat cat trebuie"
struct page *read_page(FILE *file_in)
{
	struct page *page = calloc(1, sizeof(struct page));
	fscanf(file_in, "%d", &page->id);
	// trecem peste eventualele caractere albe
	int ch = fgetc(file_in);
	while (ch != '\n' && ch != EOF)
		ch = fgetc(file_in);

	fgets(page->url, sizeof(page->url), file_in);
	page->url[strlen(page->url) - 1] = '\0';

	char *description_buf = calloc(1, 150);
	fgets(description_buf, 150, file_in);
	description_buf[strlen(description_buf) - 1] = '\0';

	page->description = calloc(1, strlen(description_buf) + 1);
	my_memcpy(page->description, description_buf, strlen(description_buf) + 1);
	free(description_buf);
	return page;
}

// citim pagina pentru un tab, initalizam id ul si initalizam stivele
struct tab *read_tab(FILE *file_in)
{
	struct tab *new_tab = calloc(1, sizeof(struct tab));
	new_tab->id = 0;
	new_tab->current_page = read_page(file_in);
	init_for_back_stacks(new_tab);
	return new_tab;
}

// citim tab -urile pentru lista auxiliara de tab-uri si le inseram in lista
void read_list(FILE *file_in, struct tabs_list *aux)
{
	int i, n;
	fscanf(file_in, "%d", &n);
	fgetc(file_in);
	for (i = 0; i < n; i++) {
		struct tab *new_tab = read_tab(file_in);
		ins_list(aux, new_tab);
		free_tab(new_tab);
	}
}

int main(void)
{
	FILE *file_in = fopen("tema1.in", "r");
	FILE *file_out = fopen("tema1.out", "w");
	struct browser *browser = calloc(1, sizeof(struct browser));

	// initializam lista cu santinela si setam tab ul curent ca fiind tab ul 0
	browser->list = init_list();
	browser->current = browser->list->next->tab;

	// declaram si citim lista
	struct tabs_list *aux = init_list();
	read_list(file_in, aux);

	// index ul tab ului ne ajuta sa avem un id unic pentru fiecare tab
	int index_tab = 0;
	char *instr = calloc(1, sizeof(char) * 30);
	//citim instructiunile
	while (fgets(instr, 30, file_in)) {
		if (strstr(instr, "NEW_TAB"))
			new_tab(browser, &index_tab);
		else if (strstr(instr, "CLOSE"))
			close(browser, file_out);
		else if (strstr(instr, "OPEN")) {
			int id = get_id(instr + 5);
			open(browser, id, file_out);
		} else if (strstr(instr, "NEXT"))
			next(browser);
		else if (strstr(instr, "PREV"))
			prev(browser);
		else if (strstr(instr, "PAGE")) {
			int id = get_id(instr + 5);
			page(browser, id, aux, file_out);
		} else if (strstr(instr, "PRINT_HISTORY")) {
			int id = get_id(instr + 14);
			print_history(browser, id, file_out);
		} else if (strstr(instr, "PRINT"))
			print(browser, file_out);
		else if (strstr(instr, "BACKWARD"))
			backward(browser, file_out);
		else if (strstr(instr, "FORWARD"))
			forward(browser, file_out);
	}
	free(instr);
	// eliberam listele si browser-ul
	free_list(aux);
	free_list(browser->list);
	free(browser);

	fclose(file_in);
	fclose(file_out);
	return 0;
}
