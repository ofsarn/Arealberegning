#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include <string.h>
#include <windows.h>
int rad_to_ddmmss ( double, int, int, char * );
int rad_to_ddmm  ( double, int, int, char * );
void pos_to_text ( double, double, int, int, char *);
/***********************************************************************
*/
    char * upcase ( char * text )
/*
*   PURPOUSE          :  Convert from lowercase to uppecase letters
*
*   Arne E. Ofstad
*   Converted to C, June 2000
***********************************************************************/
{
    int i;
    for (i=0; text[i]; i++)
    {
        if ( (text[i]>='a')&&(text[i]<='z') ) text[i] -= 32;
    }
    return text;
}

/***********************************************************************
*/
    char * lowcase ( char * text )
/*
*   PURPOUSE          :  Convert from uppercase to lowercase letters
*
*   Arne E. Ofstad
*   Converted to C, June 2000
***********************************************************************/
{
    int i;
    for (i=0; text[i]; i++)
    {
        if ( (text[i]>='A')&&(text[i]<='Z') ) text[i] += 32;
    }
    return text;
}

/***********************************************************************
*/
      int pack  ( char *text, int *length)
/*
*   PURPOSE           :  compress text by removing heading blanks and
*                        return the actual text length by discarding
*                        trailing blanks
*   PROGRAMMED BY     :  Arne Edmund Ofstad, NSKV
*   Converted to C    :  June 2000
*
***********************************************************************/
{
    int i, first, last;

/*-----------------------------------------------------------------------
  Get string length and return error if string contains no elements :
-----------------------------------------------------------------------*/
    i = 0;
    while( text[i] )
    {
        if (text[i]=='\t') text[i] = ' ';
         i++;
    }
    if ( !i )
    {
        *length = 0;
        return 0;
    }
    
/*-----------------------------------------------------------------------
  Find last used element in string and return if string is blank:
-----------------------------------------------------------------------*/
    last = i - 1;
    while ( isspace(text[last]) && (last>0) ) last--;

    if ( !last )
    {
        *length = 1;
        if (isspace(text[last])) *length = 0;
        return 1;
    } 

/*-----------------------------------------------------------------------
  Find first used element in string :
-----------------------------------------------------------------------*/
    first = 0;
    while ( isspace(text[first])) first++;

/*-----------------------------------------------------------------------
  Length of used string
-----------------------------------------------------------------------*/
    *length = last - first + 1;

/*-----------------------------------------------------------------------
  Copy string main part to start of string :
-----------------------------------------------------------------------*/
    for ( i=first; i<=last; i++)
     text[i-first] = text[i];

/*-----------------------------------------------------------------------
  Clear unused part of string :
-----------------------------------------------------------------------*/
    text[i-first] = '\0';
    return 1;
}
/************************************************************************
*/
       void pos_to_text ( double lat, double lon, int precision, int flag, char *pos_text )
/*
*
*   Purpose : Convert an input position [rad] to a text string containing the position
*             with position flag (N/S/E/W)
*
*   Declarations:  lat ......... Input latitude [rad]
*                  lon ......... Input longitude [rad]
*                  precision ... Number of digits following the integer degree
*                  flag ........ Flag for output format
*                                = 1 => output format DD:MM:SS.sss
*                                = 2 => output format DD:MM.mmmmmm
*                                = 3 => output format DD MM SS.sss
*                                = 4 => output format DD MM.mmmmmm
*                  pos_text .. Output text string 
*
*
*   Written by      :  Arne Edmund Ofstad
*   Date            :  Oct-1984
*   Converted to C  :  June 2000
*   Modified to conversion of position : Nov. 2002
*
************************************************************************/
{
     char     help1[30], help2[30];
     char     *cp;
     if ((flag==1)||(flag==3))
     {
         rad_to_ddmmss (lat, 1, precision, help1);
         rad_to_ddmmss (lon, 2, precision, help2);
     }
     else if ((flag==2)||(flag==4))
     {
         rad_to_ddmm (lat, 1, precision, help1);
         rad_to_ddmm (lon, 2, precision, help2);
     }
     else
     {
         printf(" Illegal flag used in pos_to_text \n");
     }     
     pos_text[0] = 0;
     strcat(pos_text, help1);
     strcat(pos_text, "  ");
     strcat(pos_text, help2);
     if ((flag==3)||(flag==4)) 
     {
         for(cp=pos_text;*cp;++cp) if(*cp==':') *cp = ' ';
     }

     return;
} 
/************************************************************************
*/
       int rad_to_ddmmss ( double angle_rad, int flag, int precision, char *angle_text )
/*
*
*   Purpose : Convert an input position [rad] to a text string containing the position as DD:MM:SS.sss
*             with position flag (N/S/E/W)
*
*   Declarations:  angle_rad ... Input angle [rad]
*                  flag ........ Input flag required to indicate correct sign on output
*                                = 0 => No sign (N/S/E/W) indicated on output
*                                = 1 => N/S
*                                = 2 => E/W
*                  precision ... Number of digits following the integer degree
*                  angle_text .. Output text string with format DD(D):MM:SS.sss
*
*
*   Written by      :  Arne Edmund Ofstad
*   Date            :  Oct-1984
*   Converted to C  :  June 2000
*
************************************************************************/
{
     char     text_help[30], outflag;
     int      dd, mm, ss, nchar, i, j;
     double   angle_deg, s, cc, help, PI=3.1415926535897932384626433832795;
     
/*----------------------------------------------------------------------
  Convert from radians to decimal degrees, check angle and
  set the output sign indicator 
----------------------------------------------------------------------*/
      angle_deg = angle_rad*180.0/PI;

      switch ( flag )
      {
          case 0 :
            outflag = 32;
            break;
          case 1 :
            if ( (angle_deg>90.0)||(angle_deg<-90.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'N';
            }
            else
            {
                outflag = 'S';
                angle_deg *= -1.0;
            }
            break;
          case 2 :
            if ( (angle_deg>180.0)||(angle_deg<-180.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'E';
            }
            else
            {
                outflag = 'W';
                angle_deg *= -1.0;
            }
            break;
          default :
            return 0;
      }

/*-----------------------------------------------------------------------
  Not more than 13 digits after the decimal point of degrees is accepted
-----------------------------------------------------------------------*/
      if ( precision > 13 ) precision = 13;

/*----------------------------------------------------------------------
  Split the angle in degrees, minutes and seconds
----------------------------------------------------------------------*/
      dd = (int) angle_deg;
      mm = (int) ( (angle_deg - (double)dd) * 60.0);
      s  = 3600.0*(angle_deg - (double)dd - ((double)mm)/60.0);
      cc = modf(s, &help);
      ss = (int) help;
      
/*----------------------------------------------------------------------
   Round the numbers according to the desired precision
----------------------------------------------------------------------*/
      if ( precision > 4 )
      {
          cc = floor (cc*pow(10.0,(double)(precision-4))+0.5) / pow(10.0,(double)(precision-4));
      }
      else if ( precision == 4 )
      {
          ss += (int) (cc+0.5);
          cc = 0.0;
      }
      else if (precision == 3)
      {
          ss = 10 * (int) ( ((double) ss)/10.0 + 0.5 );
          cc = 0.0;
      }
      else if (precision == 2)
      {
          mm += (int) ( ((double) ss)/60.0 + 0.5 );
          ss = 0;
          cc = 0.0;
      }
      else if (precision == 1)
      {
          mm = 10 * (int) ( ((double) mm)/10.0 + 0.5 );
          ss = 0;
          cc = 0.0;
      }
      else if (precision ==0)
      {
          dd += (int) ( ((double) mm)/ 60.0 + 0.5);
          mm = 0;
          ss = 0;
          cc = 0.0;
      }
      else
      {
          return 0;
      }

      if ( cc >= 1.0 )
      {
          cc -= 1.0;
          ss += 1;
      }
      if ( ss >= 60 )
      {
          ss -= 60;
          mm += 1;
      }
      if ( mm >= 60 )
      {
          mm -= 60;
          dd += 1;
      }

/*-----------------------------------------------------------------------
   Write the angle to the text string and return
-----------------------------------------------------------------------*/
      sprintf (text_help,"%3d:%2d:%2d",dd,mm,ss);
      nchar = precision + 2;
      if ( precision >= 5 ) nchar += 1;
      if ( precision >= 3 ) nchar += 1;
      if ( precision >= 1 ) nchar += 1;

      for (i=0; (i<=nchar)&&(i<9); i++)
      {
          angle_text[i] = text_help[i];
      }
      
      if ( nchar >= 9)                   /* extra effort required for fractional seconds*/
      {
          text_help[1] = 0;
          sprintf (text_help,"%f",cc);
          for (j=1; (i<=nchar) && (text_help[j]); i++, j++)
          {
              angle_text[i] = text_help[j];
          }
      }
      angle_text[i]   = ' ';            /* add "sign" and terminate string */ 
      angle_text[i+1] = outflag;
      angle_text[i+2] = 0;

      if ( (nchar>3) && (angle_text[4]==' ') ) angle_text[4] = '0';
      if ( (nchar>6) && (angle_text[7]==' ') ) angle_text[7] = '0';
      
      return 1;
}
/************************************************************************
*/
       int rad_to_ddmm ( double angle_rad, int flag, int precision, char *angle_text )
/*
*
*   Purpose : Convert an input position [rad] to a text string containing the position as DD:MM.mmmm
*             with position flag (N/S/E/W)
*
*   Declarations:  angle_rad ... Input angle [rad]
*                  flag ........ Input flag required to indicate correct sign on output
*                                = 0 => No sign (N/S/E/W) indicated on output
*                                = 1 => N/S
*                                = 2 => E/W
*                  precision ... Number of digits following the integer degree
*                  angle_text .. Output text string with format DD(D):MM:SS.sss
*
*
*   Written by      :  Arne Edmund Ofstad
*   Date            :  Oct-1984
*   Converted to C  :  June 2000
*
************************************************************************/
{
     char     text_help[30], outflag;
     int      dd, mm, nchar, i, j;
     double   angle_deg, cc, help, PI=3.1415926535897932384626433832795;
     
/*----------------------------------------------------------------------
  Convert from radians to decimal degrees, check angle and
  set the output sign indicator 
----------------------------------------------------------------------*/
      angle_deg = angle_rad*180.0/PI;

      switch ( flag )
      {
          case 0 :
            outflag = 32;
            break;
          case 1 :
            if ( (angle_deg>90.0)||(angle_deg<-90.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'N';
            }
            else
            {
                outflag = 'S';
                angle_deg *= -1.0;
            }
            break;
          case 2 :
            if ( (angle_deg>180.0)||(angle_deg<-180.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'E';
            }
            else
            {
                outflag = 'W';
                angle_deg *= -1.0;
            }
            break;
          default :
            return 0;
      }

/*-----------------------------------------------------------------------
  Not more than 13 digits after the decimal point of degrees is accepted
-----------------------------------------------------------------------*/
      if ( precision > 13 ) precision = 13;

/*----------------------------------------------------------------------
  Split the angle in degrees, minutes and seconds
----------------------------------------------------------------------*/
      dd = (int) angle_deg;
      mm = (int)( (angle_deg - (double)dd) * 60.0);
      cc = modf(((angle_deg - (double)dd) * 60.0), &help);
      
/*----------------------------------------------------------------------
   Round the numbers according to the desired precision
----------------------------------------------------------------------*/
      if ( precision > 2 )
      {
          cc = floor (cc*pow(10.0,(double)(precision-2))+0.5) / pow(10.0,(double)(precision-2));
      }
      else if ( precision == 2 )
      {
          mm += (int) (cc+0.5);
          cc = 0.0;
      }
      else if (precision == 1)
      {
          mm = 10 * (int) ( ((double) mm)/10.0 + 0.5 );
          cc = 0.0;
      }
      else if (precision ==0)
      {
          dd += (int) ( ((double) mm)/ 60.0 + 0.5);
          mm = 0;
          cc = 0.0;
      }
      else
      {
          return 0;
      }

      if ( cc >= 1.0 )
      {
          cc -= 1.0;
          mm += 1;
      }
      if ( mm >= 60 )
      {
          mm -= 60;
          dd += 1;
      }

/*-----------------------------------------------------------------------
   Write the angle to the text string and return
-----------------------------------------------------------------------*/
      sprintf (text_help,"%3d:%2d",dd,mm);
      nchar = precision + 4;
      if ( precision >= 3 ) nchar += 1;
      if ( precision >= 1 ) nchar += 1;

      for (i=0; (i<=nchar)&&(i<6); i++)
      {
          angle_text[i] = text_help[i];
      }
      
      if ( nchar >= 6)                   /* extra effort required for fractional minutes*/
      {
          text_help[1] = 0;
          sprintf (text_help,"%f",cc);
          for (j=1; (i<=nchar) && (text_help[j]); i++, j++)
          {
              angle_text[i] = text_help[j];
          }
      }
      angle_text[i]   = ' ';            /* add "sign" and terminate string */ 
      angle_text[i+1] = outflag;
      angle_text[i+2] = 0;

      if ( (nchar>3) && (angle_text[4]==' ') ) angle_text[4] = '0';
      
      return 1;
}
/************************************************************************
*/
       void pos_to_text_NHS ( double lat, double lon, int precision, char *pos_text )
/*
*
*   Purpose : Convert an input position [rad] to a text string containing the position as DDMMSS.sss
*
*   Declarations:  lat ......... Input latitude [rad]
*                  lon ......... Input longitude [rad]
*                  precision ... Number of digits following the integer degree
*                  pos_text .. Output text string with format DD(D)MMSS.sss
*
*
*   Written by      :  Arne Edmund Ofstad
*   Date            :  Oct-1984
*   Converted to C  :  June 2000
*   Modified to conversion of position : Nov. 2002
*   Modified to accept the NHS format:   Aug. 2003
*
************************************************************************/
{
     char     help1[30], help2[30];
     rad_to_text_NHS (lat, 0, precision, help1);
     rad_to_text_NHS (lon, 0, precision, help2);
     pos_text[0] = 0;
     strcat(pos_text, help2);
     strcat(pos_text, " ");
     strcat(pos_text, help1);
     return;
} 
/************************************************************************
*/
       int rad_to_text_NHS ( double angle_rad, int flag, int precision, char *angle_text )
/*
*
*   Purpose : Convert an input position [rad] to a text string containing the position as DDMMSS.sss
*
*   Declarations:  angle_rad ... Input angle [rad]
*                  flag ........ Input flag required to indicate correct sign on output
*                                = 0 => No sign (N/S/E/W) indicated on output
*                                = 1 => N/S
*                                = 2 => E/W
*                  precision ... Number of digits following the integer degree
*                  angle_text .. Output text string with format DD(D)MMSS.sss
*
*
*   Written by      :  Arne Edmund Ofstad
*   Date            :  Oct-1984
*   Converted to C  :  June 2000
*
************************************************************************/
{
     char     text_help[30], outflag;
     int      dd, mm, ss, nchar, i, j;
     double   sign, angle_deg, s, cc, help, PI=3.1415926535897932384626433832795;
     
/*----------------------------------------------------------------------
  Convert from radians to decimal degrees, check angle and
  set the output sign indicator 
----------------------------------------------------------------------*/
      angle_deg = angle_rad*180.0/PI;
      sign = 1.0;
      if (angle_deg < 0.0)
      {
          sign = -1.0;
          angle_deg *= -1.0;
      }

      switch ( flag )
      {
          case 0 :
            outflag = 32;
            break;
          case 1 :
            if ( (angle_deg>90.0)||(angle_deg<-90.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'N';
            }
            else
            {
                outflag = 'S';
                angle_deg *= -1.0;
            }
            break;
          case 2 :
            if ( (angle_deg>180.0)||(angle_deg<-180.0) ) return 0;
            if ( (angle_deg>=0.0) )
            {
                outflag = 'E';
            }
            else
            {
                outflag = 'W';
                angle_deg *= -1.0;
            }
            break;
          default :
            return 0;
      }

/*-----------------------------------------------------------------------
  Not more than 13 digits after the decimal point of degrees is accepted
-----------------------------------------------------------------------*/
      if ( precision > 13 ) precision = 13;

/*----------------------------------------------------------------------
  Split the angle in degrees, minutes and seconds
----------------------------------------------------------------------*/
      dd = (int) angle_deg;
      mm = (int) ( (angle_deg - (double)dd) * 60.0);
      s  = 3600.0*(angle_deg - (double)dd - ((double)mm)/60.0);
      cc = modf(s, &help);
      ss = (int) help;
      
/*----------------------------------------------------------------------
   Round the numbers according to the desired precision
----------------------------------------------------------------------*/
      if ( precision > 4 )
      {
          cc = floor (cc*pow(10.0,(double)(precision-4))+0.5) / pow(10.0,(double)(precision-4));
      }
      else if ( precision == 4 )
      {
          ss += (int) (cc+0.5);
          cc = 0.0;
      }
      else if (precision == 3)
      {
          ss = 10 * (int) ( ((double) ss)/10.0 + 0.5 );
          cc = 0.0;
      }
      else if (precision == 2)
      {
          mm += (int) ( ((double) ss)/60.0 + 0.5 );
          ss = 0;
          cc = 0.0;
      }
      else if (precision == 1)
      {
          mm = 10 * (int) ( ((double) mm)/10.0 + 0.5 );
          ss = 0;
          cc = 0.0;
      }
      else if (precision ==0)
      {
          dd += (int) ( ((double) mm)/ 60.0 + 0.5);
          mm = 0;
          ss = 0;
          cc = 0.0;
      }
      else
      {
          return 0;
      }

      if ( cc >= 1.0 )
      {
          cc -= 1.0;
          ss += 1;
      }
      if ( ss >= 60 )
      {
          ss -= 60;
          mm += 1;
      }
      if ( mm >= 60 )
      {
          mm -= 60;
          dd += 1;
      }

/*-----------------------------------------------------------------------
   Write the angle to the text string and return
-----------------------------------------------------------------------*/
      if ( sign < 0.0 )
      {
          sprintf (text_help,"%2d%2d%2d",(-1*dd),mm,ss);
      }
      else  sprintf (text_help,"%2d%2d%2d",dd,mm,ss);

      nchar = precision+1;
      if ( precision >= 4 ) nchar += 1;

      for (i=0; (i<=nchar)&&(i<6); i++)
      {
          angle_text[i] = text_help[i];
      }
      
      if ( nchar >= 6)                   /* extra effort required for fractional seconds*/
      {
          text_help[1] = 0;
          sprintf (text_help,"%f",cc);
          for (j=1; (i<=nchar) && (text_help[j]); i++, j++)
          {
              angle_text[i] = text_help[j];
          }
      }
      angle_text[i]   = 0; 

      for(i=1;i<nchar;i++) if(angle_text[i]==' ') angle_text[i] = '0';
      
      return 1;
}
/************************************************************************
*/

        void hpsort(unsigned long n, double ra[])
/*
*       heap-sort from numerical recipies in C
*
************************************************************************/
{
        unsigned long i,ir,j,l;
        double rra;

        if (n < 2) return;
        l=(n >> 1)+1;
        ir=n;
        for (;;) {
                if (l > 1) {
                        rra=ra[--l];
                } else {
                        rra=ra[ir];
                        ra[ir]=ra[1];
                        if (--ir == 1) {
                                ra[1]=rra;
                                break;
                        }
                }
                i=l;
                j=l+l;
                while (j <= ir) {
                        if (j < ir && ra[j] < ra[j+1]) j++;
                        if (rra < ra[j]) {
                                ra[i]=ra[j];
                                i=j;
                                j <<= 1;
                        } else j=ir+1;
                }
                ra[i]=rra;
        }
}
/* (C) Copr. 1986-92 Numerical Recipes Software >`. */

/************************************************************************
*/

        void hpsortf(unsigned long n, float ra[])
/*
*       Based on routine heap-sort from numerical recipies in C.
*         Modified to sort array of floats.
*
************************************************************************/
{
        unsigned long i,ir,j,l;
        float rra;

        if (n < 2) return;
        l=(n >> 1)+1;
        ir=n;
        for (;;) {
                if (l > 1) {
                        rra=ra[--l];
                } else {
                        rra=ra[ir];
                        ra[ir]=ra[1];
                        if (--ir == 1) {
                                ra[1]=rra;
                                break;
                        }
                }
                i=l;
                j=l+l;
                while (j <= ir) {
                        if (j < ir && ra[j] < ra[j+1]) j++;
                        if (rra < ra[j]) {
                                ra[i]=ra[j];
                                i=j;
                                j <<= 1;
                        } else j=ir+1;
                }
                ra[i]=rra;
        }
}
/************************************************************************
*/

        void hpsortfabs(unsigned long n, float ra[])
/*
*       Based on routine heap-sort from numerical recipies in C.
*         Modified to sort array of floats.
*         Modified to sort on absolute values neglecting the sign
*
************************************************************************/
{
        unsigned long i,ir,j,l;
        float rra;

        if (n < 2) return;
        l=(n >> 1)+1;
        ir=n;
        for (;;) {
                if (l > 1) {
                        rra=ra[--l];
                } else {
                        rra=ra[ir];
                        ra[ir]=ra[1];
                        if (--ir == 1) {
                                ra[1]=rra;
                                break;
                        }
                }
                i=l;
                j=l+l;
                while (j <= ir) {
                        if (j < ir && fabs(ra[j]) < fabs(ra[j+1])) j++;
                        if (fabs(rra) < fabs(ra[j])) {
                                ra[i]=ra[j];
                                i=j;
                                j <<= 1;
                        } else j=ir+1;
                }
                ra[i]=rra;
        }
}

/***********************************************************************
*/
      int get_ellipsoid ( char *name, double *a, double *f )
/*
*   PURPOSE           :   Select ellipsoid
*
*   Declarations      :   a ... Semimajor axis of ellipsoid
*                         f ... Flattening of the ellipsoid
*
*   PROGRAMMED BY     :  Arne Edmund Ofstad, NSKV
*   DATE              :  21 OCT 1994
*
*   Modified and
*   converted to C    :  Arne Edmund Ofstad
*                        June-2000
*
***********************************************************************/
{
    char inbuf[80];
    int   l;
    
    inbuf[0] = 0;
    if (strlen(name) > 25) sprintf(name," \0");
    strcpy(inbuf,name);
    upcase(inbuf);
    pack(inbuf,&l);
    *a = -1.0;
    
    do
    {
        if ( strstr(inbuf,"MODIFIED AIRY") )
        {
            *a = 6377340.189;
            *f = 1.0 / 299.3249646;
            sprintf(name,"MODIFIED AIRY");
        }
        else if ( strstr(inbuf,"AIRY") )
        {
            *a = 6377563.396;
            *f = 1.0 / 299.3249646;
            sprintf(name,"AIRY");
        }
        else if ( strstr(inbuf,"AUSTRALIAN"))
        {
            *a =  6378160;
            *f = 1.0 / 298.25;
            sprintf(name,"AUSTRALIAN");
        }
        else if ( strstr(inbuf,"MODIFIED BESSEL"))
        {
            *a = 6377492.018;
            *f = 1.0 / 299.1528128;
            sprintf(name,"MODIFIED BESSEL");
        }
        else if ( strstr(inbuf,"BESSEL"))
        {
            *a = 6377393.155;
            *f = 1.0 / 299.1528128;
            sprintf(name,"BESSEL");
        }
        else if ( strstr(inbuf,"CLARKE 1866"))
        {
            *a = 6378206.4;
            *f = 1.0 / 294.9786982;
            sprintf(name,"CLARKE 1866");
        }
        else if ( strstr(inbuf,"CLARKE 1880"))
        {
            *a = 6378249.145;
            *f = 1.0 / 293.465;
            sprintf(name,"CLARKE 1880");
        }
        else if ( strstr(inbuf,"MODIFIED EVEREST"))
        {
            *a = 6377304.063;
            *f = 1.0 / 300.8017;
            sprintf(name,"MODIFIED EVEREST");
        }
        else if ( strstr(inbuf,"EVEREST"))
        {
            *a = 6377276.345;
            *f = 1.0 / 300.8017;
            sprintf(name,"EVEREST");
        }
        else if ( strstr(inbuf,"FISHER 1960") || strstr(inbuf,"MERCURY") )
        {
            *a = 6378166;
            *f = 1.0 / 298.3;
            sprintf(name,"FISHER 1960 (MERCURY)");
        }
        else if ( strstr(inbuf,"MODIFIED FISHER"))
        {
            *a = 6378155.0;
            *f = 1.0 / 298.3;
            sprintf(name,"MODIFIED FISHER 1960");
        }
        else if ( strstr(inbuf,"FISHER 1968"))
        {
            *a = 6378150.0;
            *f = 1.0 / 298.3;
            sprintf(name,"FISHER 1968");
        }
        else if ( strstr(inbuf,"GRS 1967"))
        {
            *a = 6378160.0;
            *f = 1.0 / 298.247167427;
            sprintf(name,"GRS 1967");
        }
        else if ( strstr(inbuf,"GRS 1980") ||
                  strstr(inbuf,"GRS 80") ||
                  strstr(inbuf,"GRS80") ||
                  strstr(inbuf,"GRS-80") ||
                  strstr(inbuf,"GRS1980") ||
                  strstr(inbuf,"GRS-1980") ||
                  strstr(inbuf,"EUREF-89") ||
                  strstr(inbuf,"EUREF 89") ||
                  strstr(inbuf,"EUREF89") ||
                  strstr(inbuf,"EU-89") ||
                  strstr(inbuf,"EU 89") ||
                  strstr(inbuf,"EU89") )
        {
            *a = 6378137.0;
            *f = 1.0 / 298.257222101;
            sprintf(name,"GRS 1980");
        }
        else if ( strstr(inbuf,"HELMERT 1906"))
        {
            *a = 6378200.0;
            *f = 1.0 / 298.3;
            sprintf(name,"HELMERT 1906");
        }
        else if ( strstr(inbuf,"HOUGH"))
        {
            *a = 6378270.0;
            *f = 1.0 / 297.0;
            sprintf(name,"HOUGH");
        }
        else if ( strstr(inbuf,"INTERNATIONAL") || strstr(inbuf,"HAYFORD") )
        {
            *a = 6378388.0;
            *f = 1.0 / 297.0;
            sprintf(name,"INTERNATIONAL (HAYFORD)");
        }
        else if ( strstr(inbuf,"KRASSOVSKY"))
        {
            *a = 6378245.0;
            *f = 1.0 / 298.3;
            sprintf(name,"KRASSOVSKY");
        }
        else if ( strstr(inbuf,"SOUTH AMERICA"))
        {
            *a = 6378160.0;
            *f = 1.0 / 298.25;
            sprintf(name,"SOUTH AMERICA");
        }
        else if ( strstr(inbuf,"WGS 60"))
        {
            *a = 6378165.0;
            *f = 1.0 / 298.3;
            sprintf(name,"WGS 60");
        }
        else if ( strstr(inbuf,"WGS 66"))
        {
            *a = 6378145.0;
            *f = 1.0 / 298.25;
            sprintf(name,"WGS 66");
        }
        else if ( strstr(inbuf,"WGS 72") ||
                  strstr(inbuf,"WGS72")  ||
                  strstr(inbuf,"WGS-72")  )
        {
            *a = 6378135.0;
            *f = 1.0 / 298.26;
            sprintf(name,"WGS 72");
        }
        else if ( strstr(inbuf,"WGS 84")|| 
                  strstr(inbuf,"WGS84") ||
                  strstr(inbuf,"WGS-84") )
        {
            *a = 6378137.0;
            *f = 1.0 / 298.257223563;
            sprintf(name,"WGS 84");
        }
        else
        {
            printf("\n  Available ellipsoids :\n");
            printf("  ----------------------\n");
            printf("    AIRY                    GRS 1967\n");
            printf("    MODIFIED AIRY           GRS 1980\n");
            printf("    AUSTRALIAN              HELMERT 1906\n");
            printf("    BESSEL                  HOUGH\n");
            printf("    MODIFIED BESSEL         INTERNATIONAL (HAYFORD)\n");
            printf("    CLARKE 1866             KRASSOVSKY\n");
            printf("    CLARKE 1880             SOUTH AMERICA\n");
            printf("    EVEREST                 WGS 60\n");
            printf("    MODIFIED EVEREST        WGS 66\n");
            printf("    FISHER 1960 (MERCURY)   WGS 72\n");
            printf("    MODIFIED FISHER         WGS 84\n");
            printf("    FISHER 1968\n\n");
            printf("  Select ellipsoid : ");
            if ( !gets(inbuf) ) return 0;
            upcase(inbuf);
            pack(inbuf,&l);
        }
    } while ( *a < 0.0 );
    return 1;
}
void expand_norwegian ( char *text1, char *text2 )
{
    char *i, *j;
    i = text1;
    j = text2;
    while(*i)
    {
        if (*i == 'æ')
        {
            *j = 'a';
            j++;
            *j = 'e';
            j++;
        }

        else if (*i == 'Æ')
        {
            *j = 'A';
            j++;
            *j = 'E';
            j++;
        }

        else if (*i == 'ø')
        {
            *j = 'o';
            j++;
            *j = 'e';
            j++;
        }

        else if (*i == 'Ø')
        {
            *j = 'O';
            j++;
            *j = 'E';
            j++;
        }

        else if (*i == 'å')
        {
            *j = 'a';
            j++;
            *j = 'a';
            j++;
        }

        else if (*i == 'Å')
        {
            *j = 'A';
            j++;
            *j = 'A';
            j++;
        }

        else
        {
            *j = *i;
            j++;
        }

        i++;
    }
    *j = 0;
    return;
}
/**********************************************************************

    Screen handling functions
    
**********************************************************************/
void gotoxy( int x, int y)
{
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}

void getxy( int *x, int *y)
{
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    *x = csbi.dwCursorPosition.X;
    *y = csbi.dwCursorPosition.Y;
}

void clrscr()
{
    COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
    FillConsoleOutputCharacter(hConsole, TEXT(' '),dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
    SetConsoleCursorPosition(hConsole, coordScreen);
}

void clrline(int y)
{
    COORD coordScreen = {0, 0};
    DWORD cCharsWritten;
    CONSOLE_SCREEN_BUFFER_INFO csbi;
    DWORD dwConSize;
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    coordScreen.Y = y;
    GetConsoleScreenBufferInfo(hConsole, &csbi);
    dwConSize = csbi.dwSize.X;
    FillConsoleOutputCharacter(hConsole, TEXT(' '),dwConSize, coordScreen, &cCharsWritten);
    GetConsoleScreenBufferInfo(hConsole, &csbi);
/*    FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten); */
    SetConsoleCursorPosition(hConsole, coordScreen);
}
