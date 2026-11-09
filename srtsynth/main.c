//
//  main.c
//  srtsynth
//
//  Created by Larry on 11/5/26.
//

#include <stdlib.h>
#include <stdio.h>
#include <libgen.h>    // basename ()

#include "libcommon.h"
#include "drone.h"
#include "gopt.h"
#include "process.h"

#define VERSION "1.0"

int main(int argc, char **argv) {
    char *pbuf = buildcontext();
    GOPT *opts = malloc(sizeof(GOPT));
    FILE *fin;
    
    printf("%s %s-Dlib:%s-Clib:%s (%s %s Build:%s)\n\n", basename(argv[0]), VERSION, getDroneLibVer(), getCommonLibVer(),__DATE__, __TIME__,pbuf);
    
    opts->cl.argc = argc;
    opts->cl.argv = argv;
    
    if (procopt(opts)) {
        return 1;
    }
    
    char *usr = NULL;
    if (opts->xtnd) {
        logCLI(&opts->cl, VERSION,__DATE__,__TIME__,&usr);
    }
    else {
        logCLI(&opts->cl, VERSION,__DATE__,__TIME__,NULL);
    }
    
    libsetopts(opts);
    
    if ((fin=fopen(opts->infname,"r")) == NULL) {
        printf("ERROR***  Cannot open input file:\n'%s'\n\n",opts->infname);
        return 1;
    }

    process(fin);
    
    return 0;
}
