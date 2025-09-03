#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct node {

    char name[30];
    float height;
    struct node* next;

};

struct node * new_node(char n[], float h){

    struct node * nou = NULL;
    nou = (struct node *) malloc(sizeof(struct node));

    strcpy(nou -> name, n);
    nou -> height = h;
    nou -> next = NULL;

    return  nou;

}

struct node * insert(struct node * head, char n[], float h){

    struct node * ptr = head, * nou ;
    nou = new_node(n,h);

    if(!head) return nou;

    while(ptr -> next) ptr = ptr -> next;

    ptr -> next = nou;

    return head;

}

// ------------DISPLAY-----------

void display(struct node * head){

    struct node * ptr = head;
    while(ptr){
        printf("%s %.2f\n", ptr -> name, ptr -> height);
        ptr = ptr -> next;
    }

}

void dislpay_hashmap(struct node * head,int i){
    
    printf("%d: ", i);
    if(head) printf("%s", head -> name);
    printf("\n");

}

// ---------CALCUL---------

int get_index(struct node * nod, int n){

    int sum = 0;
    for (int i = 0; i< strlen(nod -> name); i++) sum += nod -> name[i];
    sum *= nod -> height;
    sum = (int) sum ;

    return sum % n;

}

int get_nr_comparari(struct node **hash, struct node * nod, int n){

    int index = get_index(nod,n), nr = 1;
    if(strcmp(nod -> name, hash[index] -> name) == 0) return nr;
    else{

        for(int i = index + 1; i < n; i++){
            nr ++;
            if( strcmp(hash[i] -> name, nod -> name ) == 0) return nr;
        }

        for(int i = 0; i < index; i++){
            nr ++;
            if( strcmp(hash[i] -> name, nod -> name ) == 0) return nr;
        }

    }

}

int get_suma_comparari(struct node ** hash, int n){

    int sum = 0;
    for ( int i = 0; i < n; i++ ){

        if(hash[i]) sum += get_nr_comparari(hash, hash[i], n);

    }

    return sum;

}






int main(){

    int dim, nr_persons, command;
    float h;
    char n[30];

    printf("Input: ");
    scanf("%d%d", &dim,&nr_persons);

    struct node * hashmap[dim], *lista = NULL;

    for (int i =0; i < dim; i++){
        hashmap[i] = NULL;
    }

    for(int i = 0; i < nr_persons; i++ ){

        scanf("%s %f", n, &h);
        lista = insert(lista, n,h);

    }

    scanf("%d", & command);

    struct node * ptr = lista;
        while(ptr){
            int index = get_index(ptr,dim);
            if(!hashmap[index])
                hashmap[index] = insert(hashmap[index], ptr -> name, ptr -> height);
            else {

                int ok = 0;
                for (int i = index; i < dim ; i++) 
                    if(!hashmap[i]) {
                        hashmap[i] = insert(hashmap[i], ptr -> name, ptr -> height);
                        ok = 1;
                        break;
                    }

                if(!ok){

                    for (int i = 0; i < index; i++)
                        if(!hashmap[i]) {
                            hashmap[i] = insert(hashmap[i], ptr -> name, ptr -> height);
                            break;
                        }

                }


            }
            ptr = ptr -> next;
        }

    switch (command){

        case 1:{

            display(lista);

            break;
        }

        case 2:{

            for ( int i = 0 ; i< dim; i++) dislpay_hashmap(hashmap[i], i);

            break;
        }

        case 3:{

            struct node * current = lista;
            while(current){

                printf("%s ", current->name);
                printf("%d\n",get_nr_comparari(hashmap, current, dim));

                current = current -> next;
            }

            break;
        }

        case 4:{

            int is_going = 1,min_comparatii;
            dim--;
            scanf("%d", &min_comparatii);
            
            while(is_going){

                dim++;
                struct node *hashmap_test[dim];
                for(int i =0; i < dim; i++) hashmap_test[i] = NULL;

                struct node * current = lista;
                is_going = 0;

                while(current){

                    int index = get_index(current, dim);
                    if(!hashmap_test[index]) hashmap_test[index] = insert(hashmap_test[index], current -> name, current -> height);
                    else{

                        int ok = 0;
                        for (int i = index + 1; i < dim; i++)
                            if(!hashmap_test[i]) {
                                hashmap_test[i] = insert(hashmap_test[i], current -> name, current -> height);
                                ok = 1;
                                break;
                            }

                        if(!ok) {

                            for (int i = 0 ;i < index; i++){
                                if(!hashmap_test[i]) {
                                hashmap_test[i] = insert(hashmap_test[i], current -> name, current -> height);
                                break;
                            }
                            }

                        }

                    }

                    current = current -> next;

            }

            //    for(int i = 0; i< dim ; i++){
            //     printf("%d: %s\n", i, hashmap_test[i]->name);
            //    }
               printf("%d %d\n", dim, get_suma_comparari(hashmap_test,dim));

            is_going = 0;
            if(get_suma_comparari(hashmap_test,dim) > min_comparatii) is_going = 1;

        
        }

        
            printf("%d", dim);

        
        
    }

        default:
            break;


  }

}