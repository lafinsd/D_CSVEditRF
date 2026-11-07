//
//  gopt.h
//  D_CSVEditRF
//
//  Created by Larry on 11/5/26.
//

#ifndef gopt_h
#define gopt_h

#define OPT_STRING "w:k"

typedef struct {
    CMD_LINE  cl;
    int       xtnd;
    char     *mission;
    char     *infname;
} GOPT;

int procopt(GOPT *);

#endif
