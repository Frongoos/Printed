#include "cell_difference_tree.h"

using namespace std;

cell_difference_node * cell_diff_add_node( cell_difference_node ** head, int Px, int Py, int Pbehaviour_routine_id, int Pbehaviour_state, bool Pgrounded){
    if (*head == nullptr){ //empty list
        cell_difference_node * new_node = new cell_difference_node;
        new_node->x=Px;
        new_node->y=Py;
        new_node->behaviour_routine_id=Pbehaviour_routine_id;
        new_node->behaviour_state=Pbehaviour_state;
        new_node->grounded=Pgrounded;
        *head=new_node;
        return *head;
    }
    else{
        cell_difference_node * new_node = new cell_difference_node;
        new_node->x=Px;
        new_node->y=Py;
        new_node->behaviour_routine_id=Pbehaviour_routine_id;
        new_node->behaviour_state=Pbehaviour_state;
        new_node->grounded=Pgrounded;

        cell_difference_node * current = *head;
        cell_difference_node * previous = current;
        int lr = -1; // -1 left 1 right,
        while (current!=nullptr){
            previous = current;
            if (Px > current->x){ // if its greater move to the right
                current=current->right;
                lr=1;
            } 
            else { //less than case
                current=current->left;
                lr=-1;
            } // save for later, may be an issue
            /*else{ // check if the difference is on the same coords,if   so  bad stuff happens
                if (Py !=current->y){ //not same coord
                    lr=-1;
                    current=current->left;
                }
                else{ // same coord, replace diff node
                    current->behaviour_state=Pbehaviour_state;
                    current->behaviour_routine_id=Pbehaviour_routine_id;
                    current->grounded=Pgrounded;
                }
            }
            */
        }
        if (lr==1){ //right
            previous->right = new_node;
        }
        else {
            previous->left = new_node;
        }   
        return new_node;
    }
    
}
void cell_diff_clear( cell_difference_node *head){
    if (head==nullptr){
        return;
    }
    cell_diff_clear(head->left);
    cell_diff_clear(head->right);
    free(head);
    
}