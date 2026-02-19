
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

/** @brief rekursivt sorter nodene til grupper av 2 noder */
static lnode_t sort_nodes(){

}


static cmp_n_combine()



void list_sort(list_t *list) {// den her e ny 
    





}