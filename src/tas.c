#include "tas.h"
#include "global_var.h"
heap *create_heap(int cap)
{
    heap *h = malloc(sizeof(heap));
    h->capacity = cap;
    h->taille = 0;
    h->data = malloc(sizeof(heap_node) * cap);
    return h;
}
void liberer_heap(heap *h)
{
    free(h->data);
    free(h);
}
heap_node extraire_min(heap *h)
{
    heap_node min = h->data[0]; // copie la valeur avant d'ecraser

    h->taille--;
    h->data[0] = h->data[h->taille]; // dernier element a la racine

    int i = 0;
    while (1)
    {
        int left = 2 * i + 1;
        int right = 2 * i + 2;
        int mini = i;

        if (left < h->taille && h->data[left].distance < h->data[mini].distance)
            mini = left;
        if (right < h->taille && h->data[right].distance < h->data[mini].distance)
            mini = right;

        if (mini == i)
            break;

        heap_node tmp = h->data[i];
        h->data[i] = h->data[mini];
        h->data[mini] = tmp;
        i = mini;
    }
    return min;
}
void ajouter_un(heap *h, int idx, float dist)
{
    if (h->taille == h->capacity)
    {
        h->capacity *= 2;
        h->data = realloc(h->data, h->capacity * sizeof(heap_node));
    }
    h->data[h->taille].distance = dist;
    h->data[h->taille].idx = idx;
    h->taille++;

    int i = h->taille - 1;
    while (i > 0 && h->data[i].distance < h->data[((i - 1) / 2)].distance)
    {
        heap_node tmp = h->data[i];
        h->data[i] = h->data[((i - 1) / 2)];
        h->data[((i - 1) / 2)] = tmp;
        i = ((i - 1) / 2);
    }
}
int empty_head(heap *h)
{
    if (h->taille == 0)
    {
        return 1;
    }
    return 0;
}