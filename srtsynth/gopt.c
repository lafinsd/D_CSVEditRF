//
//  gopt.c
//  D_CSVEditRF
//
//  Created by Larry on 11/5/26.
//


#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <unistd.h>

#include "libcommon.h"
#include "drone.h"
#include "gopt.h"

int procopt(GOPT *p) {
    int lastoptind=1,gopt;
    
    mkoptinfo(OPT_STRING);
    
    p->xtnd    = 0;
    p->mission = NULL;
    
    opterr = 0;   // suppress error message from getopt()
    while ((gopt=getopt(p->cl.argc, p->cl.argv, OPT_STRING)) != -1) {
        switch (gopt) {
            case 'w':
                p->mission = optarg;
                break;
                
            case 'k':
                p->xtnd = 1;
                break;
                
            case '?':
            default:
                printf("ERROR***  Illegal option \"%s\"\n\n", p->cl.argv[lastoptind]);
                return(1);
        }
        
        lastoptind = optind;
    }
    
    if ((p->mission != NULL) && !missionisvalid(&(p->mission))) {
        return 1;
    }
    printf("opind: %d  argc: %d\n\n",optind,p->cl.argc);
    if (optind == p->cl.argc) {
        printf("ERROR*** Missing input file\n\n");
        return 1;
    }
    else if (optind != (p->cl.argc-1)) {
        printf("ERROR***  Too many arguments\n\n");
        return 1;
    }
    
    p->infname = p->cl.argv[p->cl.argc-1];
    return 0;
}
