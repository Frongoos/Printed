#include "cell_coord_linked_list.h"

using namespace std;
cell_coord_node * cell_add_end( cell_coord_header *header){
    //only head case
    if (header->next==NULL){
        header->next = (cell_coord_node*) malloc(sizeof(cell_coord_node));
        header->last=header->next;
        return header->next;
    }
    else{
        header->last->next= (cell_coord_node*) malloc(sizeof(cell_coord_node));
        header->last=header->last->next;
        return header->last;
    }
}
