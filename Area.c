#include <stdio.h>
#include <math.h>
#include <ctype.h>
#include <time.h>
#include <string.h>
#include <direct.h>

int inllh ( double *, double *, double *, int);
int get_ellipsoid ( char *, double *, double *);
void getlim (double, double [], double [], int, int, double[]);
void get_dlon (double, double *, double [], double [], int, double *, FILE *, double, double, double, double, double, double, double, double);
int intersection ( double, double, double [], double [], double *, double *);
char * upcase ( char * );
double get_reflat(double, double, double, double, double, double, double);
int get_lon_eq_area ( double, double, double [], double [], double *, double *, double, double, double, double);
void    glldir (const double a, const double f, double lat1, double lon1, double *lat2, double *lon2, double s, double faz, double *baz);
void    gllinv (const double a, const double f, double lat1, double lon1, double lat2, double lon2, double *s, double *faz, double *baz);

/***********************************************************************
*
                   Program Area
*
*   PURPOSE           :  Calculate the area limited by a polygon
*                        defined on an input file.
*
*   PROGRAMMED BY     :  Arne Edmund Ofstad, NSKV
*   DATE              :  December, 2004
*
***********************************************************************/
int main ( void )
{
    FILE          *infile,*logfile, *plofile;
    int           npol, ncol, ecol, i, const_lat;
    char          infile_name[100], logfile_name[100], 
                  text[132], ellipsoid_name[25];
    time_t        ltime;
    char          *ch;
    double        lat1, lat2, A, F, B, C, E2, EM2, alpha, beta, gamma, delta,
                   dlat, dlon, latmean, area, xvec[3], lat, lon, coslat, rm, rn, 
                   total_area, v, latsign, lonsign, minlat, maxlat, minlon, maxlon, 
                   lat_pol[10000], lon_pol[10000], s, faz, baz; 
    const double  Pi   =  3.141592653589793238,
                   dn   =  10.0;
    minlat = minlon = 1.e30;
    maxlat = maxlon = -1.e30;
    
/*-----------------------------------------------------------------------
  Open input and output files :
-----------------------------------------------------------------------*/
    do {
        infile_name[0] = 0;
        printf("  Input file (polygon file) : ");
        if ( !gets(infile_name) ) return 1;
        infile = fopen( infile_name, "r");
        if ( !infile)
        {
            perror ("\nUnable to open input file");
        }
    } while ( !infile );
    do {
        logfile_name[0] = 0;
        printf("  Logfile ................. : ");
        if ( !gets(logfile_name) ) return 2;
        logfile = fopen( logfile_name, "w");
        if ( !logfile)
        {
            perror ("\nUnable to open logfile");
        }
    } while ( !logfile );
    plofile = fopen("area.bna","w");
        
/*-----------------------------------------------------------------------
  Select ellipsoid: 
-----------------------------------------------------------------------*/
    ellipsoid_name[0] = 0;
    get_ellipsoid ( ellipsoid_name, &A, &F );
    B = A*(1.0 - F);
    C = A/B*A;
    E2 = 1.0 - pow(B/A, 2.0); 
    EM2 = pow(A/B, 2.0) - 1.0; 
    alpha = E2*(0.5 + E2*((3.0/8.0) + E2*((5.0/16.0) + E2*(35.0/128.0)))) + 1.0;
    beta  = E2*(1.0/6.0 + E2*((3.0/16.0) + E2*((3.0/16.0) + E2*(35.0/192.0))));
    gamma = E2*E2*((3.0/80.0) + E2*((1.0/16.0) + E2*(5.0/64.0)));
    delta = E2*E2*E2*((1.0/112.0) + E2*(5.0/256.0));

/*-----------------------------------------------------------------------
  Ask if the area boundaries between two points of constant latitude
  are defined by the constant latitude or by the geodetic line :
-----------------------------------------------------------------------*/
    const_lat = -1;
    do{
        text[0] = 0;
        printf("  The area bounds are generally defined by the geodetic line between polygon points\n");
        printf("  Should the CONSTANT LATITUDE be used as bounday between subsequent polygon points having the same latitude? [y/n]: ");
        if ( !gets(text) ) return 3;
        upcase(text);
        if (strchr(text,'Y')) const_lat = 1;
        if (strchr(text,'N')) const_lat = 0;
    }while( (const_lat!=0) && (const_lat!=1) );
    
/*-----------------------------------------------------------------------
  Write data to logfile :
-----------------------------------------------------------------------*/
    fprintf( logfile,"Area calculation: ");
    time( &ltime );
    fprintf( logfile,"      %s",asctime(localtime(&ltime)));
    getcwd( text, (size_t)300 );
    fprintf( logfile,"Input file ... : %s\\%s\n\n", text, infile_name);

    fprintf( logfile,"Ellipsoid used for calculations : %s\n", ellipsoid_name);
    fprintf( logfile,"    a   = %12.4lf m\n", A);
    fprintf( logfile,"    1/f = %12.8lf \n\n", (1.0/F));

/*-----------------------------------------------------------------------
  Read polygon file :
-----------------------------------------------------------------------*/
    npol = 0;
    ecol = -1;
    ncol = -1;

    do{
        printf("  Column for east coordinate  [0,1,...] : ");
        scanf("%d", &ecol);
        printf("  Column for north coordinate [0,1,...] : ");
        scanf("%d", &ncol);
    }while( (ncol<0) || (ecol<0) );


    while ( !feof(infile) )
    {
        text[0] = 0;
        fgets (text, 132, infile);
        
        /* Check the sign of the positions */
        upcase(text);
        latsign = lonsign = 1.0;
        if (ch = strchr(text,'N'))
        {
            latsign = 1.0;
            *ch = ' ';
        }
        else if (ch = strchr(text,'S'))
        {
            latsign =  -1.0;
            *ch = ' ';
        }
        if (ch = strchr(text,'E'))
        {
            lonsign = 1.0;
            *ch = ' ';
        }
        else if (ch = strchr(text,'W'))
        {
            lonsign = -1.0;
            *ch = ' ';
        }

/*-----------------------------------------------------------------------
  Read data from text string:
  Input data format:
  latitude N/S longitude E/W
  all coordinates are given as decimal degrees (ddd.dddddddd)
-----------------------------------------------------------------------*/
        if (sscanf(text, "%lf %lf", &xvec[0], &xvec[1])==2)
        {
            /* Convert to radians */
            lat = xvec[ncol]*Pi/180.0*latsign;
            lon = xvec[ecol]*Pi/180.0*lonsign;
            lat_pol[npol] = lat;
            lon_pol[npol] = lon;

            /* Area limitations */
            if (lat > maxlat) maxlat = lat;
            if (lat < minlat) minlat = lat;
            if (lon > maxlon) maxlon = lon;
            if (lon < minlon) minlon = lon;

/*-----------------------------------------------------------------------
  Interpolate a point between two points with same latitude if the geodetic line
  (and not the constant latitude) should be used as area border.
-----------------------------------------------------------------------*/
            if ( !(const_lat) && (npol>=1) && (fabs(lat_pol[npol-1]-lat_pol[npol])<1.e-12) )
            {
                gllinv (A, F, lat_pol[npol-1], lon_pol[npol-1], lat_pol[npol], lon_pol[npol], &s, &faz, &baz );
                glldir (A, F, lat_pol[npol-1], lon_pol[npol-1], &lat, &lon, (s/2.0), faz, &baz );
                lat_pol[npol+1] = lat_pol[npol];                
                lon_pol[npol+1] = lon_pol[npol];                
                lat_pol[npol] = lat;
                lon_pol[npol] = lon;
                if (lat > maxlat) maxlat = lat;
                if (lat < minlat) minlat = lat;
                if (lon > maxlon) maxlon = lon;
                if (lon < minlon) minlon = lon;
                ++npol;
            }
            ++npol;
            print("%5d %12.8lf %12.8lf \n", npol, lon*180/Pi, lat*180/Pi ); // test for feil
        }
    }

/*-----------------------------------------------------------------------
  Close the polygon if it is not already closed
-----------------------------------------------------------------------*/
    coslat = cos((lat_pol[0]+lat_pol[npol-1])/2.0);
    v = sqrt (1.0 + EM2 * coslat*coslat);
    rn= C/v;     
    rm= rn/v/v;
    if ( sqrt( pow((lat_pol[0]-lat_pol[npol-1])*rm,2.0) +
               pow((lon_pol[0]-lon_pol[npol-1])*rn*coslat,2.0) ) > 0.1)
    {
        lat_pol[npol] = lat_pol[0];
        lon_pol[npol] = lon_pol[0];

/*-----------------------------------------------------------------------
  Interpolate a point between two points with same latitude if the geodetic line
  (and not the constant latitude) should be used as area border.
-----------------------------------------------------------------------*/
        if ( !(const_lat) && (npol>=1) && (fabs(lat_pol[npol-1]-lat_pol[0])<1.e-12) )
        {
            gllinv (A, F, lat_pol[npol-1], lon_pol[npol-1], lat_pol[npol], lon_pol[npol], &s, &faz, &baz );
            glldir (A, F, lat_pol[npol-1], lon_pol[npol-1], &lat, &lon, (s/2.0), faz, &baz );
            lat_pol[npol+1] = lat_pol[npol];                
            lon_pol[npol+1] = lon_pol[npol];                
            lat_pol[npol] = lat;
            lon_pol[npol] = lon;
            if (lat > maxlat) maxlat = lat;
            if (lat < minlat) minlat = lat;
            if (lon > maxlon) maxlon = lon;
            if (lon < minlon) minlon = lon;
            ++npol;
        }
 
        ++npol;
    }

/*-----------------------------------------------------------------------
  Test print :
-----------------------------------------------------------------------*/
     fprintf(plofile," , , %d\n", -npol);
     for(i=0;i<npol;++i) fprintf(plofile,"%lf %lf\n", lon_pol[i]*180.0/Pi, lat_pol[i]*180.0/Pi); 

/*-----------------------------------------------------------------------
  Loop on latitude increments of maximum dn m (dn = 1 km)
-----------------------------------------------------------------------*/
    total_area = 0.0;
    lat1 = minlat;
    do{
        coslat = cos(lat1);
        v = sqrt (1.0 + EM2 * coslat*coslat);
        rn= C/v;     
        rm= rn/v/v;
        dlat = dn/rm;
        lat2 = lat1 + dlat;
        if ( lat2 > maxlat ) lat2 = maxlat;
        
/*-----------------------------------------------------------------------
  Get longitude interval for the selected latitude belt
-----------------------------------------------------------------------*/
        get_dlon (lat1, &lat2, lat_pol, lon_pol, npol, &dlon, plofile, A, F, C, EM2, alpha, beta, gamma, delta);

/*-----------------------------------------------------------------------
  Calculate the area for the current latitude interval
-----------------------------------------------------------------------*/
        latmean = (lat1 + lat2)/2.0;
        dlat = lat2 - lat1;
        area    = 4.0*Pi*B*B*(
                  alpha*cos(latmean)*sin(dlat/2.0) - 
                  beta*cos(3.0*latmean)*sin(1.5*dlat) +
                  gamma*cos(5.0*latmean)*sin(2.5*dlat) -
                  delta*cos(7.0*latmean)*sin(3.5*dlat) )*(dlon)/(2.0*Pi);

/*-----------------------------------------------------------------------
  Sum the areas to get the total area:
-----------------------------------------------------------------------*/
        total_area += area;
        fprintf(logfile,"lat1: %13.12lf lat2: %13.12lf dlon: %13.12lf area: %13.10lf total_area: %13.10lf\n",
                         lat1*180.0/Pi, lat2*180.0/Pi, dlon*180.0/Pi, area*1.e-6, total_area*1.e-6);
        lat1 = lat2;
        if ( lat1 >= maxlat ) break;
    }while(lat1<maxlat);

    
    printf("\n The area is   : %lf m^2  (%lf km^2)\n", total_area, total_area*1.e-6);
    return 0;
}

 
/***********************************************************************
*/

  void get_dlon (double lat1, double *lat2, double lat_pol[], double lon_pol[], int npol, double *dlon, FILE *plofile,
                 double A, double F, double C, double EM2, double alpha, double beta, double gamma, double delta)

/*
*   PURPOSE           :  Find the intersection between the polygon lines and the
*                        specified latitudes (n1 and n2)
*   
*   Declarations         Parameter type A : Unchanged at return
*                        Parameter type B : Possibly changed at return
*
*             Type A  :  lat1 .... Southern latitude of intersection (input value [radians])
*                        lat_pol   vector of latitude values defining the polygon [radians]
*                        lon_pol   vector of longitude values defining the polygon [radians]
*                        npol .... Number of values in lat_pol and lon_pol
*
*             Type B  :  lat2 .... Northern latitude of intersection (input value [radians])
*                        nx ...... Number of intersection for the selected latitude interval
*                        x ....... Vector of intersections 
*
*     Externals       :  None
*
*   PROGRAMMED BY     :  Arne Edmund Ofstad, NSKV
*   DATE              :  January 2005
*
***********************************************************************/
{
    double t,  line1[4], line2[4], lat, lon, x[100];
    int    i, j, ic[100], ierr, nx, nc;
    const double  Pi   =  3.141592653589793238;

/*-----------------------------------------------------------------------
   Loop through all polygon points :
-----------------------------------------------------------------------*/
    nc = 0;
    for(i=0; i<(npol-1); ++i)
    {

/*-----------------------------------------------------------------------
   The latitude lat1 lies between the polygon points [i] and [i+1] (increasing latitude) :
-----------------------------------------------------------------------*/
        if ( (lat_pol[i] <= (lat1)) && (lat_pol[i+1] > (lat1)) )
        {
            ic[nc] = i;
            ic[nc+1] = i+1;
            nc += 2;

/*-----------------------------------------------------------------------
   Move lat2 (the northernmost latitude) if polygon point lies between lat1 and lat2 :
-----------------------------------------------------------------------*/
            if ( lat_pol[i+1] < (*lat2) ) *lat2 = lat_pol[i+1];
        }

/*-----------------------------------------------------------------------
   The latitude lat1 lies between the polygon points [i] and [i+1] (decreasing latitude) :
-----------------------------------------------------------------------*/
        else if ( (lat_pol[i] > (lat1)) && (lat_pol[i+1] <= (lat1)) )
        {
            ic[nc] = i;
            ic[nc+1] = i+1;
            nc += 2;

/*-----------------------------------------------------------------------
   Move lat2 (the northernmost latitude) if polygon point lies between lat1 and lat2 :
-----------------------------------------------------------------------*/
            if ( lat_pol[i] < (*lat2) ) *lat2 = lat_pol[i];
        }
    }

    if ( nc <= 2 )
    {
        *dlon = 0.0;
        return;
    }

/*-----------------------------------------------------------------------
   Calculate the reference latitude as the latitude which divides the
   area between the two parallels lat1 and lat2 in two equal areas:
-----------------------------------------------------------------------*/
/*
    reflat = zbrent_reflat(lat1, *lat2, eps1, alpha, beta, gamma, delta, &ierr);
    if (ierr) printf(" ** get_dlon ** Error calculating reflat %d \n", ierr);
    reflat = (lat1 + (*lat2))/2.0;
*/    
    
/*-----------------------------------------------------------------------
  Interpolate values of intersection :
-----------------------------------------------------------------------*/
    nx = 0;
    for(i=0; i<nc; i+=2)
    {
        line1[0] = lat_pol[ic[i]];
        line1[1] = lon_pol[ic[i]];
        line1[2] = lat_pol[ic[i+1]];
        line1[3] = lon_pol[ic[i+1]];
        
        line2[0] = lat1;
        line2[1] = *lat2;

        ierr = get_lon_eq_area ( A, F, line1, line2, &lat, &lon, alpha, beta, gamma, delta);
        if (ierr) printf(" ** get_dlon ** Error finding the longitude of equal area %d \n", ierr);
        x[nx] = lon;
        nx += 1;
    }
        
/*-----------------------------------------------------------------------
  Sort the x values :
-----------------------------------------------------------------------*/
    for (i=0; i<(nx-1); ++i)
    {
        for ( j=nx-1; j>i; --j)
        {
            if (x[j-1] > x[j])
            {
                t = x[j-1];
                x[j-1] = x[j];
                x[j] = t;
            }
        }
    }

/*-----------------------------------------------------------------------
  Calculate the longitude interval :
-----------------------------------------------------------------------*/
    *dlon = 0.0;
    for (i=0; i<(nx-1); i += 2)
    {
        *dlon += x[i+1] - x[i];
/*-----------------------------------------------------------------------
  Test print :
-----------------------------------------------------------------------*/
        fprintf(plofile," , , -2\n");
        fprintf(plofile," %15.13lf %15.13lf\n", x[i]*180.0/Pi, lat*180.0/Pi);
        fprintf(plofile," %15.13lf %15.13lf\n", x[i+1]*180.0/Pi, lat*180.0/Pi);
    }
   
    return;
}



