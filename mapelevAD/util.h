//
//  util.h
//  D_CSVEditRF
//
//  Created by Larry on 11/26/26.
//

#ifndef util_h
#define util_h

typedef struct {
    FILE *csvin;
    FILE *elevin;
    FILE *csvout;
} IO;

#define  HEIGHTCOL  4
#define  PREFXLEN   1

int initio(char *,IO *);
int make_elev(IO *);

#endif
