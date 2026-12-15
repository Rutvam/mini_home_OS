#include <stddef.h>
#include <stdint.h>
#include "../../function.h"
#define HEAP_SIZE 524288
uint8_t heap[HEAP_SIZE];
size_t heap_used;

struct s_block {
    size_t size;
    int free;
    struct s_block *next;
};

void *base_addr;

// Fonction pour trouver un bloc libre existant (First Fit)
struct s_block *find_free_block(struct s_block **last, size_t size) {
    struct s_block *current = base_addr;
    while (current && !(current->free && current->size >= size)) {
        *last = current;
        current = current->next;
    }
    return current;
}

// Fonction pour créer / allouer un nouveau bloc à la fin de la heap
struct s_block *request_space(struct s_block *last, size_t size) {
	size_t total_size = size + sizeof(struct s_block);
	if (heap_used + total_size > HEAP_SIZE) {
		return NULL; // Plus de place dans la heap
	}
	// Récupérer l'emplacement du nouveau bloc dans le tableau heap
	struct s_block *new_block = (struct s_block *)&heap[heap_used];
	new_block->size = size;
	new_block->next = NULL;
	new_block->free = 0;
	// Lier le nouveau bloc à la liste chaînée
	if (last) {
		last->next = new_block;
	}
	heap_used += total_size;
	return new_block;
}

void *kmalloc(size_t size)
{
	if (size == 0) {
		return NULL;
	}

	// Alignement sur 8 octets
	size = (size + 7) & ~(size_t)7;

	struct s_block *block;

	if (!base_addr) {
		// Premier malloc : on initialise le premier bloc
		struct s_block *last = NULL;
		block = request_space(last, size);
		if (!block) {
		    return NULL;
		}
		base_addr = block;
	} else {
		// On cherche un bloc libre existant (réutilisation)
		struct s_block *last = base_addr;
		block = find_free_block(&last, size);
		if (!block) {
			// Aucun bloc libre trouvé, on en demande un nouveau
			block = request_space(last, size);
			if (!block) {
				return NULL;
			}
		} else {
			// Un bloc libre a été trouvé, on le marque comme occupé
			block->free = 0;
			// Optionnel : tu pourrais implémenter un "split" si le bloc est beaucoup trop grand
		}
	}

	// On retourne l'adresse mémoire située juste APRES la structure s_block
	return (void *)(block + 1);
}

void kfree(void *ptr)
{
	// Rien à libérer
	if (ptr == NULL) {return;}
	// Retrouver le header
	struct s_block *block = (struct s_block *)ptr - 1;
	// Vérifier que le bloc est déjà libre
	if (block->free) {return;}
	// Libérer le bloc
	block->free = 1;
}

void *kcalloc(size_t count, size_t size);
void *krealloc(void *ptr, size_t size);
