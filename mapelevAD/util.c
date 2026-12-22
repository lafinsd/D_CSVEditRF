//
//  util.c
//  D_CSVEditRF
//
//  Created by Larry on 11/26/26.
//

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "drone.h"
#include "libcommon.h"
#include "util.h"

int initio(char *mission,IO *io) {
    char      fpath[200];
    DLST_INFO dlist;
    
    char *csvpath;  // AirData csv source directory
    if (buildadatapath(mission, &csvpath)) {
        printf("ERROR*** buildadatapath()  %s:%d",__func__,__LINE__);
        return 1;
    }
    
    if (dgetdirfilelist(csvpath, &dlist, T_CSVFILE) != 1) {
        printf("ERROR***  Directory '%s' must contain singular AirData '.csv' file\n\n",csvpath);
        return 1;
    }
   
    sprintf(fpath,"%s%s",csvpath,dlist.flist[0]);
    if ((io->csvin=fopen(fpath,"r")) == NULL) {
        printf("ERROR***  Can't open '%s\n\n)",fpath);
        return 1;
    }
    
    char *prcspath; // output directory: modified .csv file
    if (builddprcspath(mission, &prcspath)) {
        printf("ERROR*** builddprcspath()  %s:%d",__func__,__LINE__);
        return 1;
    }
    sprintf(fpath,"%s/%s%s",prcspath,ELEVCSV,dlist.flist[0]);
    if (file_exists(fpath)) {
        printf("ERROR***  Output file '%s' already exists\n\n",fpath);
        return 1;
    }
    if ((io->csvout=fopen(fpath,"w")) == NULL) {
        printf("ERROR***  Can't open '%s\n\n)",fpath);
        return 1;
    }
    
    char *wspath;  // input directory: elevation info
    if (builddwspath(mission, &wspath)) {
        printf("ERROR*** builddwspath()  %s:%d",__func__,__LINE__);
        return 1;
    }
    sprintf(fpath,"%s%s",wspath,GPSELEVFN);
    if ((io->elevin=fopen(fpath,"r")) == NULL) {
        printf("ERROR***  Can't open '%s'\n\n",fpath);
        return 1;
    }
    
    free(csvpath);
    free(prcspath);
    free(wspath);
    dmylstfree(&dlist);
    
    return 0;
}

#define BUFSZ 2000

int make_elev(IO *io) {
    char inbuf[BUFSZ],elevbuf[BUFSZ];
    FILE *fin=io->csvin,*fout=io->csvout,*felev=io->elevin;
    char *cp,*loc,*curelev;
    int   nxtelevline,curinline,done = 0;
    int   takeoffalt;
    
    
    // Switch Python vs. original drone MSL and drone AGL column headings
    fgets(inbuf,BUFSZ,fin);
    cp = strchr(inbuf,'\n');
    sprintf(cp,",py_MSL_at_drone_location,py_drone_AGL\n");
    {
        char *cp = colexchange(inbuf,ADHGTABVGRND,PYDAGL);
        char *cp1 = colexchange(cp,ADHGTMSL,PYMSL);
        fputs(cp1,fout);
        free(cp);
        free(cp1);
    }

    fgets(inbuf,BUFSZ,fin);
    curinline = 2;
    
    fgets(elevbuf,BUFSZ,felev);
    fgets(elevbuf,BUFSZ,felev);
    
    loc = fldloc(elevbuf,3);
    *(strchr(loc,'.')) = '\0';
    curelev = strdup(loc);
    sscanf(curelev,"%d",&takeoffalt);
    fgets(elevbuf,BUFSZ,felev);
    sscanf(elevbuf+PREFXLEN,"%d",&nxtelevline);
    
    while (!done) {
        while (curinline < nxtelevline) {
            char *outbuf1,*outbuf2;
            
            cp  = strchr(inbuf,'\n');
            *cp = ',';
            
            {
                float fheight;
                int   intelev,intheight,hag,len;
                
                sscanf(curelev,"%d",&intelev);
                sscanf(fldloc(inbuf,ADHGTABVTO),"%f",&fheight);
                fheight+=.5;
                intheight = (int)fheight;
                hag = takeoffalt + intheight - intelev;
                
                sprintf(cp+1,"%s,%d,%d\n",curelev,hag,intheight);
                char *tmpline = colcopy(inbuf,ADHGTABVTO,(len=countcols(inbuf)-1));
                sprintf(fldloc(tmpline,len)-1,"\n");
                strcpy(inbuf,tmpline);
                free(tmpline);
            }

            // Switch Python vs. original drone MSL and drone AGL column data
            outbuf1 = colexchange(inbuf,ADHGTABVGRND,PYDAGL);
            outbuf2 = colexchange(outbuf1,ADHGTMSL,PYMSL);
            
            fputs(outbuf2,fout);
            
            free(outbuf1);
            free(outbuf2);
            
            if (fgets(inbuf,BUFSZ,fin) == NULL) {
                done = 1;
                break;
            }
            curinline++;
        }
        if (!done) {
            loc = fldloc(elevbuf,3);
            *(strchr(loc,'.')) = '\0';
            free(curelev);
            curelev = strdup(loc);
            if (fgets(elevbuf,BUFSZ,felev) == NULL) {
                nxtelevline = 100000;
                continue;
            }
            sscanf(elevbuf+PREFXLEN,"%d",&nxtelevline);
        }
    }
    
    fclose(fin);
    fclose(fout);
    fclose(felev);
    
    return 0;
}

