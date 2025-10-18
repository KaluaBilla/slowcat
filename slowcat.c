/*
 * slowcat - A cat command with controllable output speed
 * Usage: slowcat [--speed|-s CHARS_PER_SEC] [FILE...]
 *        cat file | slowcat [--speed|-s CHARS_PER_SEC]
 * 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <getopt.h>
#include <time.h>

#define DEFAULT_SPEED 100  // characters per second

void print_usage(const char *progname) {
    fprintf(stderr, "Usage: %s [--speed|-s CHARS_PER_SEC] [FILE...]\n", progname);
    fprintf(stderr, "  If no FILE specified, reads from stdin\n");
    fprintf(stderr, "  --speed, -s: Characters per second (default: %d)\n", DEFAULT_SPEED);
    fprintf(stderr, "\nExamples:\n");
    fprintf(stderr, "  %s --speed 50 file.txt\n", progname);
    fprintf(stderr, "  cat file.txt | %s -s 200\n", progname);
}

void slowcat_file(FILE *fp, double delay_us) {
    unsigned char c;
    size_t n;
    struct timespec ts;
    
    ts.tv_sec = (time_t)(delay_us / 1000000);
    ts.tv_nsec = (long)((delay_us - (ts.tv_sec * 1000000)) * 1000);
    
    while ((n = fread(&c, 1, 1, fp)) == 1) {
        fwrite(&c, 1, 1, stdout);
        fflush(stdout);
        
        if (delay_us > 0) {
            nanosleep(&ts, NULL);
        }
    }
}

int main(int argc, char *argv[]) {
    int speed = DEFAULT_SPEED;
    int opt;
    double delay_us;
    
    static struct option long_options[] = {
        {"speed", required_argument, 0, 's'},
        {"help",  no_argument,       0, 'h'},
        {0, 0, 0, 0}
    };
    
    
    while ((opt = getopt_long(argc, argv, "s:h", long_options, NULL)) != -1) {
        switch (opt) {
            case 's':
                speed = atoi(optarg);
                if (speed <= 0) {
                    fprintf(stderr, "Error: Speed must be a positive integer\n");
                    return 1;
                }
                break;
            case 'h':
                print_usage(argv[0]);
                return 0;
            default:
                print_usage(argv[0]);
                return 1;
        }
    }
    
    
    delay_us = (speed > 0) ? (1000000.0 / speed) : 0;
    
    
    if (optind >= argc) {
        slowcat_file(stdin, delay_us);
    } else {
        
        for (int i = optind; i < argc; i++) {
            FILE *fp;
            
            if (strcmp(argv[i], "-") == 0) {
                fp = stdin;
            } else {
                fp = fopen(argv[i], "rb");
                if (!fp) {
                    fprintf(stderr, "Error: Cannot open file '%s'\n", argv[i]);
                    continue;
                }
            }
            
            slowcat_file(fp, delay_us);
            
            if (fp != stdin) {
                fclose(fp);
            }
        }
    }
    
    return 0;
}
