#include "kv.h"
#include <string.h>
#include <stdlib.h>

kv_t *kv_init(size_t capacity){
    if (capacity == 0){
        return NULL;
    }
    kv_t *table = malloc(sizeof(kv_t));
    if (table == NULL){
        return NULL;
    }

    table -> capacity = capacity;
    table -> count = 0;

    table -> entries = calloc(sizeof(kv_entry_t), capacity);
    if (table -> entries == NULL){
        return NULL;
    }
    return table;
}

size_t hash(const char *val, size_t capacity){
    size_t hash = 0x1234567890;
    while(*val){
        hash ^= *val;
        hash = hash << 8;
        hash += *val;
        val++;
    }

    return hash % capacity;
}

/*fn kv_put
 * params:
 * - db: a pointer to the db
 * - key: a pointer to the key value
 * - value: a pointer to the value itself
 * returns: the index of the key, otherwise on
 * error, returns -1
 */

int kv_put(kv_t *db, const char *key, const char *value){
    if(!db || !key || !value) return -1;

    size_t idx = hash(key, db -> capacity);

    for (size_t i = 0; i < db->capacity; i++){
        size_t real_idx = (idx + i) % db -> capacity;
        kv_entry_t *entry = &db -> entries[real_idx];
        //the key is already set, updating
        if (entry -> key &&
            entry -> key != TOMBSTONE &&
            !strcmp(entry -> key, key)){
                char *newval = strdup(value);
                if (!newval) return -1;
                entry -> value = newval;
                return real_idx;
            }
        // land in a slot that is "empty"
        // null or tombstone
        if (!entry -> key || entry -> key == TOMBSTONE){
            char *newval = strdup(value);
            char *newkey = strdup(key);
            if (!newval || !newkey){
                free(newkey);
                free(newval);
                return -1;
            }
            entry -> value = newval;
            entry -> key = newkey;
            db -> count++;
            return real_idx;
        }
    }

    //The db is occupied;
    return -1;
}


/*
 * fn kv_get
 * params:
 * - db: a pointer to the db
 * - key: a pointer to the key value
 * returns the value for the key, or NULL if the key is not found
 */

char *kv_get(kv_t *db, const char *key){
    if (!db || !key) return NULL;

    size_t idx = hash(key, db->capacity);

    for (size_t i = 0; i < db->capacity; i++){
        size_t real_idx = (idx + i) % db->capacity;

        kv_entry_t *entry = &db->entries[real_idx];

        if (entry->key == NULL){
            return NULL;
        }

        if (entry->key != TOMBSTONE && strcmp(entry->key, key) == 0){
            return entry->value;
        }
    }
    return NULL;
}


int   kv_delete(kv_t *db, const char *key);


void  kv_free(kv_t *db);
