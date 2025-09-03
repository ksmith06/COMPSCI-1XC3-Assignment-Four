// CODE 1: Include necessary library(ies)
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "myDSlib.h"

// -----------------
Record* table = NULL; // DO NOT CHANGE: A global pointer to save the read data from csv files (a pointer to array of Records)
size_t table_size = 0;// DO NOT CHANGE: A global variable showing the number of rows (number of Records) read from csv files (rows in table)
// -----------------

// CODE 2: ADD more global variables if you need

// CODE 3: Implement all the functions here

unsigned int hash_string(const char* str) 
{
    unsigned long hash = 5381;
    int c;

    while ((c = *str++))
        hash = ((hash << 5) + hash) + c;  // hash * 33 + c

    return (unsigned int)(hash % INDEX_SIZE);
}

// removes any quotes from either end of the input string
char* removeQuotes(char* str)
{
    if (str[0] == '\"') str += 1;

    int len = 0;
    while (str[len] != '\0') { len++; }

    if (str[len - 1] == '\"') str[len - 1] = '\0';

    return str;
}

// opens a csv file, formats the contents as Records
// and adds them to the array "table"
void read_file(char* fileName)
{
    FILE* file = fopen(fileName, "r");

    // this will be written over repeatedly and at the 
    // end of each loop the contents will be copied to the table
    Record recordToAdd;

    char buffer[1000];

    // while there are still lines in the file
    while (!feof(file))
    {
        // populate the buffer
        fgets(buffer, 1000, file);
        
        // repeatedly split the buffer by commas, and then 
        // remove quotes at the start and end of the string

        char* token = removeQuotes(strtok(buffer, ","));
        strcpy(recordToAdd.transaction_id, token);

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.price = atoi(token);

        token = removeQuotes(strtok(NULL, ","));
        sscanf(token, "%d-%d-%d 00:00", &recordToAdd.date.year, &recordToAdd.date.month, &recordToAdd.date.day);

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.postcode, token);

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.property_type = token[0];

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.old_new = token[0];

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.duration = token[0];

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.paon, token);

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.saon, token);

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.street, token);

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.locality, token);

        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.town, token);
        
        // dynamically allocate space for district
        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.district = strdup(token);
        
        token = removeQuotes(strtok(NULL, ","));
        strcpy(recordToAdd.county, token);

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.record_status = token[0];

        token = removeQuotes(strtok(NULL, ","));
        recordToAdd.blank_col = token[0];


        // increase the size of the table and add the
        // current record to the table
        table_size += 1;
        if (table == NULL) { table = malloc(sizeof(Record)); }
        else { table = realloc(table, table_size * sizeof(Record)); }
        table[table_size - 1] = recordToAdd;

        // go to the next char so we get past \n and know if we hit eof
        fgetc(file);
    }    

    // close the file
    fclose(file);
} 

// free the table
void free_table()
{
    for (size_t i = 0; i < table_size; i++)
    {
        free(table[i].district);
    }

    free(table);
}

// free the hashmap
void free_index(IndexEntry** index)
{
    for (int i = 0; i < INDEX_SIZE; i++)
    {
        IndexEntry* current = index[i];

        while (current != NULL)
        {
            IndexEntry* temp = current;
            current = current->next;
            free(temp->key);
            free(temp);
        }
    }

    free(index);
}

// create a hashtable
IndexEntry** createIndexOnStreet(Record* table, size_t table_size)
{
    IndexEntry** hashMap = calloc(INDEX_SIZE, sizeof(IndexEntry*));

    for (size_t i = 0; i < table_size; i++)
    {
        int index = hash_string(table[i].street);
        IndexEntry* entryToAdd = malloc(sizeof(IndexEntry));
        entryToAdd->record_ptr = &table[i];
        entryToAdd->key = strdup(table[i].street);
        entryToAdd->next = hashMap[index];

        hashMap[index] = entryToAdd;
    }

    return hashMap;
}

// search the table for records with the target street name in O(n)
void searchStreetLinear(Record* table, size_t table_size, const char* target_street, bool printFlagLinearSearch)
{
    for (size_t i = 0; i < table_size; i++)
        if (strcmp(table[i].street, target_street) == 0)
        {
            if (printFlagLinearSearch)
            {
                printf("Match found (linear): Street = %s | ", table[i].street);
                printf("Price = %u | ", table[i].price);
                printf("Postcode %s = | ", table[i].postcode);
                printf("Date = %d-%02d-%02d\n", table[i].date.year, table[i].date.month, table[i].date.day);
            }
        }
}

// search the hashmap for records with the the target street name in O(1)
void searchStreet(IndexEntry** index, const char* target_street, bool printFlagHashIndexSearch)
{
    IndexEntry* current = index[hash_string(target_street)];

    while (current != NULL)
    {
        if (strcmp(current->key, target_street) == 0)
        {
            if (printFlagHashIndexSearch)
            {
                printf("Match found: Street = %s | ", current->record_ptr->street);
                printf("Price = %u | ", current->record_ptr->price);
                printf("Postcode = %s | ", current->record_ptr->postcode);
                printf("Date = %d-%02d-%02d\n", current->record_ptr->date.year, current->record_ptr->date.month, current->record_ptr->date.day);
            }
        }
        current = current->next;
    }
}

// count the unused slots in the hashmap
int count_unused_slots(IndexEntry** index)
{
    int ctr = 0;

    for (int i = 0; i < INDEX_SIZE; i++)
        if (index[i] == NULL) ctr++;

    return ctr;
}