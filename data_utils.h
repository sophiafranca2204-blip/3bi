#ifndef DATA_UTILS_H
#define DATA_UTILS_H

typedef struct {
    int dia;
    int mes;
    int ano;
} TData;

int isDate(const TData *data);
TData lerDataValida(void);

#endif // DATA_UTILS_H