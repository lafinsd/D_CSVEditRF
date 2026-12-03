//
//  main.c
//  mapelevAD
//
//  Created by Larry on 11/26/26.
//

#include <stdlib.h>
#include <stdio.h>
#include <libgen.h>    // basename ()

#include "libcommon.h"
#include "drone.h"
#include "gopt.h"
#include "util.h"

#define VERSION "1.0"

int main(int argc, char **argv) {
    char *pbuf = buildcontext();
    GOPT *opts = malloc(sizeof(GOPT));
    IO    io;
    
    printf("%s %s-Dlib:%s-Clib:%s (%s %s Build:%s)\n\n", basename(argv[0]), VERSION, getDroneLibVer(), getCommonLibVer(),__DATE__, __TIME__,pbuf);
    
    opts->cl.argc = argc;
    opts->cl.argv = argv;
    
    if (procopt(opts)) {
        return 1;
    }
    
    if (initio(opts->mission,&io)) {
        return 1;
    }
  
    make_elev(&io);
    
    return 0;
}

