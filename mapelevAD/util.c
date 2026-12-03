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

static char *colcopy(char *,int,int);
static char *colexchange(char *,int,int);
static int maxcoldiff(char *);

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
        printf("ERROR***  Can't open '%s\n\n)",fpath);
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
    
    fgets(inbuf,BUFSZ,fin);
    cp = strchr(inbuf,'\n');
    sprintf(cp,",py_MSL_at_drone_location,py_drone AGL\n");
    fputs(inbuf,fout);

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

            outbuf1 = colcopy(inbuf,ADHGTABVGRND,PYDAGL);
            outbuf2 = colcopy(outbuf1,ADHGTMSL,PYMSL);
            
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

static char *colcopy(char *inbuf,int tocol,int fromcol) {
    char *newline;
    int len = countcols(inbuf)-1;
    
    if ((tocol > len) || (fromcol > len) || (tocol < 0) || (fromcol < 0)) {
        printf("ERROR***  Column spec out of range (%s:%d)\n\n",__func__,__LINE__);
        exit(1);
    }
    
    newline = calloc(1,strlen(inbuf)+maxcoldiff(inbuf)+1);
    sprintf(newline,"%s",inbuf);
    
    char *to   = fldloc(newline,tocol);
    char *from = fldloc(newline,fromcol);
    
    if (tocol < fromcol) {
        while (*from != ',' && *from != '\n') {
            *to++ = *from++;
        }
        sprintf(to,",%s",fldloc(inbuf,tocol+1));
    }
    if (tocol > fromcol) {
        
        while (*from != ',') {
            *to++ = *from++;
        }
        if (tocol < len) {
            sprintf(to,",%s",fldloc(inbuf,tocol+1));
        }
        else {
            sprintf(to,"\n");
        }
    }
    
    return newline;
}

static char *colexchange(char *inbuf,int col1,int col2) {
    char *s1;
    char *s2,*s3,*cp;
    
    {
        int tmp = countcols(inbuf)-1;
        
        if ((col1 > tmp) || (col2 > tmp) || (col1 < 0) || (col2 < 0)) {
            printf("ERROR***  Column spec out of range (%s:%d)\n\n",__func__,__LINE__);
            exit(1);
        }
        if (col1 > col2) {
            tmp  = col1;
            col1 = col2;
            col2 = tmp;
        }
    }
    
    s1 = calloc(1,strlen(inbuf)+maxcoldiff(inbuf)+1);
    
    sprintf(s1,"%s",inbuf);
    
    s2 = colcopy(s1,col1,col2);
    s3 = colcopy(s1,col2,col1);
    
    cp  = fldloc(s2,col2);
    *cp = '\0';
    
    sprintf(s1,"%s",s2);
    cp  = fldloc(s3,col2);
    strcat(s1,cp);
    
    return s1;
}

static int maxcoldiff(char *line) {
    int   numc = countcols(line)-1;
    char *next,*now=line,*cp;
    long  diff,max=0,min=1000;
    
    for (int i=1;i<numc;++i) {
        next = fldloc(line,i);
        diff = next - now;
        
        if (diff > max) {
            max = diff;
            cp=now;
        }
        
        if (diff < min) {
            min = diff;
        }
        
        now = next;
    }
    
    return (int)(max-min);
}
