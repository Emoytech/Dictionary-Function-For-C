#include <stdio.h>
#include "kv.h"

int main(){
    kv_t *table = kv_init(1024);
    printf("%p\n", table);
    printf("%ld\n", table -> capacity);

    kv_put(table, "hee", "haha");
    kv_put(table, "hee", "hoho");
    kv_put(table, "lala", "hoho");
    for (int i = 0; i < table-> capacity; i++){
        if (table-> entries[i].key){
            printf("%d\t%s\t%s\n",i, table->entries[i].key, table->entries[i].value);
        }
    }
}
