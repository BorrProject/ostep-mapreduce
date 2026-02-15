#include "mapreduce.h"
#include <assert.h>
#include <bits/getopt_core.h>
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

static void
unix_error(char* msg, int err)
{
    fprintf(stderr, "%s: %s\n", msg, strerror(err));
    exit(1);
}

FILE*
Fopen(char* file, char* opts)
{
    FILE* fd = fopen(file, opts);
    if (!fd) {
        fprintf(stderr, "%s, ", file);
        unix_error("Fopen", errno);
    }
    return fd;
}

void
Map(char* file_name)
{
    FILE* fp = Fopen(file_name, "r");
    char* line = NULL;
    size_t size = 0;
    while (getline(&line, &size, fp) != -1) {
        char *token, *dummy = line;
        while ((token = strsep(&dummy, " \t\n\r")) != NULL) {
            if (strlen(token)) {
                MR_Emit(token, "1");
            }
        }
    }
    free(line);
    fclose(fp);
}

void
Reduce(char* key, Getter get_next, int partition_number)
{
    int count = 0;
    char* value;
    while ((value = get_next(key, partition_number)) != NULL)
        count++;
    printf("%s %d\n", key, count);
}

int
main(int argc, char* argv[])
{
    int mappers = 10;
    int reducers = 10;
    char opt;
    int opt_n = 0;
    while ((opt = getopt(argc, argv, "m:r:")) >= 0) {
        switch (opt) {
            case 'm':
                mappers = atoi(optarg);

                break;
            case 'r':
                reducers = atoi(optarg);
        }
        opt_n++;
    }
    MR_Run(argc - opt_n,
           &argv[opt_n],
           Map,
           mappers,
           Reduce,
           reducers,
           MR_DefaultHashPartition);
}
