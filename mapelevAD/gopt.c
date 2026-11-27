//
//  gopt.c
//  D_CSVEditRF
//
//  Created by Larry on 11/26/26.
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
    
    p->mission = NULL;
    
    opterr = 0;   // suppress error message from getopt()
    while ((gopt=getopt(p->cl.argc, p->cl.argv, OPT_STRING)) != -1) {
        switch (gopt) {
            case 'w':
                p->mission = optarg;
                break;
                
            case '?':
            default:
                printf("ERROR***  Illegal option \"%s\"\n\n", p->cl.argv[lastoptind]);
                return(1);
        }
        
        lastoptind = optind;
    }
    
    if (p->mission == NULL) {
        printf("ERROR***  Missing Mission\n\n");
        return 1;
    }
    else if (!missionisvalid(&(p->mission))) {
        return 1;
    }
    
     if (optind != (p->cl.argc)) {
        printf("ERROR***  Too many arguments\n\n");
        return 1;
    }

    return 0;
}
