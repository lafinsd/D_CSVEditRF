//
//  gopt.h
//  D_CSVEditRF
//
//  Created by Larry on 11/26/26.
//

#ifndef gopt_h
#define gopt_h

#define OPT_STRING "w:"

typedef struct {
    CMD_LINE  cl;
    char     *mission;
} GOPT;

int procopt(GOPT *);

#endif
