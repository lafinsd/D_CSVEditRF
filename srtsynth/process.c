//
//  process.c
//  D_CSVEditRF
//
//  Created by Larry on 11/7/26.
//

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#include "drone.h"

/*
#define VIDONOFF  108
#define BUFLEN   7000
#define CMPSTRT  "True"
#define CMPSTRF  "False"
*/
#define VIDONOFF  26
#define BUFLEN   7000
#define CMPSTRT  "1"
#define CMPSTRF  "0"
typedef enum {
    VID_UNDEF,
    VID_ON,
    VID_OFF
} VID_STATE;

static VID_STATE sVid = VID_UNDEF;

static int ncmpfld(char *src,char *cmp, char stop);


int process(FILE *fin) {
    int  line = 1;
    char buf[BUFLEN];
    
    // Skip header
    fgets(buf,BUFLEN,fin);
    
    while (fgets(buf,BUFLEN,fin) != NULL) {
        char *vid;
        
        line++;
        if ((vid=fldloc(buf,VIDONOFF)) == NULL) {
            printf("ERROR*** Could not find field number %d\n\n",VIDONOFF);
            return 1;
        }
        
        if (!ncmpfld(vid,CMPSTRT,',')) {
            if (sVid == VID_OFF) {
                printf(" video switched on:  line %5d\n",line);
            }
            sVid = VID_ON;
        }
        else {
            if (sVid == VID_ON) {
                printf(" video switched off: line %5d\n",line);
            }
            sVid = VID_OFF;
        }
    }
    
    if (sVid == VID_ON) {
        printf("[video switched off: line %5d]\n",line);
    }
    
    return 0;
}

// 'cmp' must be a null terminated string.
static int ncmpfld(char *src,char *cmp, char stop) {
    char *cp  = strchr(src,stop);
    long  len = cp-src;
    
    if (strlen(cmp) != len) {
        return 1;
    }
    
    char *buf = calloc(1,len+1);
    
    strncpy(buf,src,len);
    
    int ret = strcasecmp(buf,cmp) ? 1 : 0;
    
    free(buf);
    return ret;
}
