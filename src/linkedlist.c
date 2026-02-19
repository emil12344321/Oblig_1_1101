
#include "list.h"

#include <stdlib.h>


typedef struct lnode lnode_t;
struct lnode {
    lnode_t *next;
    lnode_t *prev;
    void *item;
};

struct list {
     lnode_t *head;
    lnode_t *tail;
    size_t length;
    cmp_fn cmpfn;
};

struct list_iter {
     list_t *list;
    lnode_t *node;
};

// formålet til linkedlist.c er å lagre disse funkjsonene for å kunne gjøre dem med cmpfn 
//      - lage tom liste til cmfpn 
//      - ødelegge lista
//      - osv....


static lnode_t *newnode(void *item) { // den her 
    lnode_t newnode = malloc(sizeof(node_t));
    newnode.next;
    newnode.prev;
    newnode.item;


}
/**  @brief lager ny tom liste*/
/**  @returns peker til ny tom liste eller retunrere NULL ved feil*/
list_t *list_create(cmp_fn cmpfn) {
    list_t *list = malloc(sizeof(list_t)); // allokere minne til liste_strukturen 
    if (list == NULL){
        return NULL;

    }
    list->head = NULL; // sette dem lik NULL siden listen er tom 
    list->tail = NULL; // og sånn at 'iter' vet når den har nådd en av endene.
    list->cmpfn = cmpfn;
    list->length = 0;
    return list;
}

void list_destroy(list_t *list, free_fn item_free) { // skal gå gjennom listen og frigjøre minne til alle nodene
    lnode_t *node = list->head; //starter på første node
    while (node != NULL){ 
    lnode_t *next = node->next; //lagre neste node
        if (item_free != NULL){ // hvis noden har ett item
            item_free(node->item); //bruk frigjørings funksjon
        }
        free(node);//frigjør nåverende node strukturen
        node = next;// går til neste node
    }
    
    free(list);// frigjør liste strukturen
}

size_t list_length(list_t *list) {
    return list->length;
}

int list_addfirst(list_t *list, void *item) {
    if (list == NULL){
        return -1;
    }
    lnode_t *add_first_node = malloc(sizeof(lnode_t));

    if (add_first_node == NULL){ //sjekk om malloc gikk bra
    return -1;}


    add_first_node->item = item; // gir den nye noden et item 
    add_first_node->next = list->head; // setter den til å peke til den første noden i listen 
    add_first_node->prev = NULL;// setter prev til NULL fordi det her skal bli første node
    
    if (list->head != NULL){ // hvis listen ikke er tom finnes det en gammel head
        list->head->prev = add_first_node; // så da må vi sette prev til peke til den nye noden våres
    }
    // no som head sin prev er oppdatert kan vi sette head 
    list->head = add_first_node;//feltet i listen til å peke til den nye node vår
    list->length += 1; // teller at vi har lagt til en node

    if (list->tail == NULL){//hvis listen er tom 
        list->tail = add_first_node;// blir den nye noden både head og tail
    }

    return 0;
}

int list_addlast(list_t *list, void *item) {// kopierte add_first og endre 
    if (list == NULL){ //                   typ head til tail, og prev til next, og sånn
        return -1;
    }
    lnode_t *add_last_node = malloc(sizeof(lnode_t));

    if (add_last_node == NULL){ //sjekk om malloc gikk bra
        return -1;
    }


    add_last_node->item = item; // gir den nye noden et item 
    add_last_node->next = NULL; // setter den til å peke til NULL.endret 
    add_last_node->prev = list->tail;// koble gammel tail frem til den neste nye noden
    if (list->tail != NULL){// hvis listen ikke er tom
        list->tail->next = add_last_node; // pek gammel tail til ny tail(add_last_node)
    }
    
    if (list->head == NULL){ //hvis listen er tom 
        list->head = add_last_node;// blir den nye noden både head og tail
    } 
    list->tail = add_last_node;// ny node blir tail
    list->length += 1; // teller at vi har lagt til en node



    return 0;   
}

void *list_popfirst(list_t *list) {//skal fjerne noden men returne item til bruker?
    if (list == NULL|| list->head == NULL){  // hvis lista e tom return feil
        panic("list_popfirst kalt på en tom liste");
    }
    
    lnode_t *tmp = list->head; //lagre head i tmp peker
    void *item = tmp->item;//lagre item i tmp peker også

     list->head = tmp->next; // flytt head til neste siden vi skal "poppe" nåverende node

    if (list->head != NULL){ // hvis listen av bare har en node
        list->head->prev = NULL;// sett prev til NULL
    } else { // er lista tom
        list->tail = NULL;
    }
    free(tmp); //frigjør det som tmp peker på (gamle head)

    list->length -= 1; //oppdatere lengden til listen 

    return item;
}

void *list_poplast(list_t *list) {
      if (list == NULL|| list->tail == NULL){  // hvis lista e tom return feil
        panic("list_poplast kalt på en tom liste");
    }
    
    lnode_t *tmp = list->tail; //lagre head i tmp peker
    void *item = tmp->item;//lagre item i tmp peker også

     list->tail = tmp->prev; // flytt head til neste siden vi skal "poppe" nåverende node

    if (list->tail != NULL){ // hvis liste bare har en node
        list->tail->next = NULL;// sett prev til NULL
    } else { // er lista tom
        list->head = NULL;
    }
    free(tmp); //frigjør det som tmp peker på (gamle head)

    list->length -= 1; //oppdatere lengden til listen 

    return item; // gi item tilbake til brukern


}

int list_contains(list_t *list, void *item) {// den har skal si om det er et item i noden eller ikke
    if (list == NULL){//hvis listen er tom return feil
        return -1;
    }
    lnode_t *node = list->head;// gå til head
    while (node != NULL){//mens noden ikke er tom 
        if (list->cmpfn(node->item,item)==0){//hvis compare funkjsonen har ett item
            return 1; //fant element
        }
        node = node->next;// gå til neste node

    }
    return 0;
}
/** @brief bruker treg og rask peker til å finne midten av lenket liste */
/** @return en peker til noden mest i midten av funkjsonen  */
static lnode_t *finn_midten(lnode_t *head){
    if (head == NULL){
        return NULL;
    }
    lnode_t *slow = head; 
    lnode_t *fast = head->next;
    while (slow->next != NULL && fast->next != NULL){
        slow = slow->next;
        fast = fast->next->next;

    }
    return slow;
}
 

/** @brief Fletter to sorterte lister sammen til én sortert liste */
static lnode_t *merge(lnode_t *left, lnode_t *right, cmp_fn cmpfn) {
    if (left == NULL) return right;
    if (right == NULL) return left;
    
    lnode_t *result = NULL;
    
    // Sammenlign og velg minste node
    if (cmpfn(left->item, right->item) <= 0) {
        result = left;
        result->next = merge(left->next, right, cmpfn);
    } else {
        result = right;
        result->next = merge(left, right->next, cmpfn);
    }// 
    
    if (result->next != NULL) {
        result->next->prev = result;
    }
    result->prev = NULL;
    
    return result;
}

/** @brief Rekursiv mergesort for lenket liste */
static lnode_t *mergesort_nodes(lnode_t *head, cmp_fn cmpfn) {
    // dette er base case
    if (head == NULL || head->next == NULL) {
        return head;
    }
    
    // Finn midten
    lnode_t *mid = finn_midten(head);// peker til midten av lista
    lnode_t *right_half = mid->next;// def høyre side som den som er next for midten 
    
    // Del listen i to
    mid->next = NULL; // setter ->next til noden i midten til NULL fordi dette skal dele listen
    if (right_half != NULL) {// hvis vi har opnått base case(der vi har alle noder i egne lister)
        right_half->prev = NULL;  // setter prev til NULL fordi listen har bare en node
    }
    
    // Sorter hver halvdel rekursivt
    lnode_t *left = mergesort_nodes(head, cmpfn); //kaller mergesort for å sammenligne 2 lister
    lnode_t *right = mergesort_nodes(right_half, cmpfn);// med noder og setter den største til først
    
    // Flett sammen
    return merge(left, right, cmpfn); //setter sammen de 2 sorterte listene  
}


/* ---- list iterator ---- */

list_iter_t *list_createiter(list_t *list) {//lage iter
    list_iter_t *iter = malloc(sizeof(list_iter_t));

    if (iter == NULL){ //sjekk om malloc gikk bra
        return NULL;
    }
    iter->list = list; // kobler iterator til lista
    iter->node = list->head;//starter på head

    return iter;//returner iter
}

void list_destroyiter(list_iter_t *iter) {//fri iter
    free(iter);
}

int list_hasnext(list_iter_t *iter) {//sjekker om listen er ferdig iterert | om iter er exhausted
    if (iter == NULL ||iter->node->item == NULL){
    // hvis iter ikke funker eller det ikke finnes noen node å peke på
        return 0;  //gi feil
    }
    if (iter->node->item !=NULL){//hvis noden har item
        return 1;
    }
    else { // hvis noden ikke har item. 
        return 0;
    }

}

void *list_next(list_iter_t *iter) {//hent item og gå videre
    if (iter == NULL || iter->node == NULL) {// hvis iterator ikke ser på node eller node den ser på er tom 
        return NULL;// gi feil
    }
    void *item = iter->node->item; // hent nåværende item
    iter->node = iter->node->next; // gå til neste node
    return item;
}

void list_resetiter(list_iter_t *iter) {//gå tilbake til starten av lista
    if(iter == NULL){//hvis iter er på slutten av lista
        return;
    }
    iter->node = iter->list->head;//gåt til head av lista


}






