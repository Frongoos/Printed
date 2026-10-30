#include "cell_coord_linked_list.h"

using namespace std;

cell_coord_node * cell_add_end(cell_coord_node **header , cell_coord_node ** tail, int x , int y){
    cell_coord_node * new_node = new cell_coord_node;
    new_node->x=x;
    new_node->y=y;
    if (*header==nullptr){ // empty list case
        (*header) = new_node;
        (*tail) = (*header);

        return (*header);
    }
    else{
        // allocate memory at tail
        (*tail)->next = new_node; // last node points to new node
        (*tail)=new_node; // moving tail pointer down to new node
        return (*tail);
    }

}

void cell_remove_head(cell_coord_node ** header , cell_coord_node ** tail){
    if ((*header)->next==nullptr){// if head is the only item
        free( (*header) );
    }
    else{
        cell_coord_node * temp_head = (*header);
        (*header) = (*header)->next;
        free(temp_head);
        if ((*header)->next==nullptr){ //if the new head is now the last item in the list
            (*tail)=(*header);
        }
    }
}

int cell_remove_node(cell_coord_node * previous_node, cell_coord_node ** tail){
    
    
    //checking if the "previous" is actual just the end

    if (previous_node->next==nullptr){
        cout << "CELL REMOVE NODE CALL : \"PREVIOUS NODE\" is the last node of list" << endl;
        return -1;
    }
    // checking if the node is the last 

    if (previous_node->next->next==nullptr){
        free(previous_node->next);
        previous_node->next=nullptr;
        (*tail)=previous_node;
        return 0;
    }
    else{ // tail is untouched
        cell_coord_node * temp = previous_node->next; //to be removed, tail is
        previous_node->next=temp->next;
        free(temp);
        return 0;
    }
}
