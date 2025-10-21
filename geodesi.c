#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define Pi  3.141592653589793238
#define rho (180.0/Pi)

double sign(double x, double y)
{
    if ( y < 0 ) return (-1.0*fabs(x));
    return fabs(x);
}

/*****************************************************************************************
*/
        double reduced_latitude( double Lat, double A, double F)
/*
       Purpose           : Convert ellipsoidal latitude to reduced latitude
       Source            : W. Torge "Geodesy, 3rd edition" page 95
       Parameters        : Lat      Geodetic latitude [rad]
                         : A        Semimajor axis [m]
                         : F        Flattening of ellipsoid [m]
       Testing           : September 2007 by Lars Koren Nesheim and Arne Edmund Ofstad
*****************************************************************************************/
{
    return atan2(sin(Lat)*(1.0-F),cos(Lat));
}


/*****************************************************************************************
*/
        double M_curv_radius( double Lat, double A, double F)
/*
        Purpose          : Calculate the meridian radius of curvature at a given latitude
        Source           : W. Torge "Geodesy, 3rd edition" page 95
        Parameters       : Lat      Geodetic latitude [rad]
                         : A        Semimajor axis [m]
                         : F        Flattening of ellipsoid [m] 
        Testing          : September 2007 by Lars Koren Nesheim                         
*****************************************************************************************/
{
    double ee; //squared first eccentricity
    ee = (F*(2.0-F)) ;
    return (A*(1.0-ee) / pow(1.0-ee*pow(sin(Lat), 2), 3.0/2.0));
}


/******************************************************************************************
*/
        double N_curv_radius( double Lat, double A, double F)
/*

        Purpose          : Calculate the radius of curvature in the prime vertical
        Source           : W. Torge "Geodesy, 3rd edition" page 96
        Parameters       : Lat      Geodetic latitude [rad]
                         : A        Semimajor axis [m]
                         : F        Flattening of ellipsoid [m] 
        Testing          : September 2007 by Lars Koren Nesheim                           
******************************************************************************************/
{
    double B, ee;
    
    B = A*(1.0-F);
    ee = 1.0 - (B/A)*(B/A);
    return ( A / sqrt(1.0-ee*pow(sin(Lat),2.0)));
}


/*****************************************************************************************
*/
            void llhxyz(double *X, double *Y, double *Z,
                        double Lat, double Lon, double h,
                        double  A, double F)
/*
*       Language        : C
*       Purpose         : Conversion from geodetic coordinates to cartesian earth-centered
*                         coordinates in given datum.
*
*       Declarations    Parameter type A : Unchanged at return
*                       Parameter type B : Possibly changed at return
*
*               Type A  : A ..... Semi-major axis of ellipsoid
*                         F ..... Flattening of ellipsoid
*                         LAT ... Geodetic lattitude [rad]
*                         LON ... Geodetic longitude [rad]
*                         h ..... Height above ellipsoid [m]
*
*               Type B  : X ..... Pointer to the X-coordinate
*                         Y ..... Pointer to the Y-coordinate
*                         Z ..... Pointer to the Z-coordinate
*
*       Externals       : None
*       Programmed by   : Kjell-Tore Haustveit, Norwegian Hydrographic Service
*       Date            : 16 June 2000
*       Testing         : September 2007 by Lars Koren Nesheim and Arne Edmund Ofstad
******************************************************************************************/
{
    double B, N, ee;
    B = A*(1.0-F);
    ee = 1.0 - (B/A)*(B/A);
    N = ( A / sqrt(1.0-ee*sin(Lat)*sin(Lat)));

    *X = (N+h)*cos(Lat)*cos(Lon);
    *Y = (N+h)*cos(Lat)*sin(Lon);
    *Z = (N*(B/A)*(B/A)+h)*sin(Lat);
}

/*****************************************************************************************
*/
        void xyzllh(double *Lat, double *Lon, double *h,
                    double X, double Y, double Z, double A, double F)
/*
*       Language        : C
*       Purpose         : Conversion from cartesian earth-sentered coordinates to
*                         geodetic coordinates in the given datum. 
*
*       Declarations    Parameter type A : Unchanged at return
*                       Parameter type B : Pssibly changed at return
*
*               Type A  : A ..... Semi-major axis of ellipsoid
*                         F ..... Flattening of ellipsoid
*                         X ..... Pointer to the X-coordinate
*                         Y ..... Pointer to the Y-coordinate
*                         Z ..... Pointer to the Z-coordinate
*
*               Type B  : LAT ... Geodetic lattitude [rad]
*                         LON ... Geodetic longitude [rad]
*                         h ..... Height above ellipsoid [m]
*
*       Externals       : None
*       Programmed by   : Kjell-Tore Haustveit, Norwegian Hydrographic Service
*       Date            : 16 June 2000
*       Testing         : September 2007 by Lars Koren Nesheim 
******************************************************************************************/
{
    double P, Theta, st, ct, N, E;
    E = F*(2.0-F);
    *Lon  = atan2(Y,X);
    P     = sqrt(X*X + Y*Y);
    Theta = atan2(Z,(P*(1.0-F)));
    st    = sin(Theta);
    ct    = cos(Theta);
    *Lat  = atan2(Z+E/(1.0-F)*A*st*st*st,P-E*A*ct*ct*ct);
    N     = A/sqrt(1.0-E*sin(*Lat)*sin(*Lat));
    *h    = (P/cos(*Lat)) - N;
    return;
}
void glldir (const double a, const double f, 
                         double lat1, double lon1, 
                         double *lat2, double *lon2, 
                         double s, double faz, double *baz)
/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
C      Geodesic long-line ( iterative ) direct solution after T. Vincenty
C      Modified Rainsford's methode with Helmert's elliptical terms
C      Effective in any azimuth and at any distance short of antipodal
C
C      References: (1) Survey Review, No. 176, 1975, pp. 88-93
C                  (2) Survey Review, No. 180, 1976, p.  294
C
C      A       Semi-Major Axis of the reference ellipsoide
C      f       Flattening
C      Lat/Lon in radians, positive North & East
C      Az      in radians clockwise from North
C      Geodesic distance in same unit as A
C
C      Programmed for VAX-11/780 by L. Pfeifer, DMA/GSS
       
Converted to c by AEO - April 2004
       Testing: September 2007 by Lars Koren Nesheim and Arne Edmund Ofstad
C+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
{
    double  r, tu, sf, cf, cu, su, sa, c2a, x, c, d, y, sy, cy, cz, e, glon1;
    const double TOL   = 0.3e-20,
                 PI    = 3.141592653589793238,
                 TWOPI = PI + PI;
    glon1 = -lon1;
    r  = -f + 1.0;
    tu = tan(lat1)*r;
    sf = sin(faz);
    cf = cos(faz);
    *baz = 0.0;
    if (cf != 0.0) *baz = atan2(tu, cf)*2.0;
    cu  = 1.0 / sqrt(tu*tu + 1.0);
    su  = tu*cu;
    sa  = cu*sf;
    c2a = -sa*sa + 1.0;
    x   = sqrt( (1.0/r/r - 1.0)*c2a + 1.0) + 1.0;
    x   = (x - 2.0)/x;
    c   = 1.0 - x;
    c   = (x*x/4.0 + 1.0)/c;
    d   = (0.375*x*x - 1.0)*x;
    tu  = s/r/a/c;
    y   = tu;
    do {
        sy = sin(y);
        cy = cos(y);
        cz = cos((*baz)+y);
        e  = cz*cz*2.0 - 1.0;
        c = y;
        x = e*cy;
        y = e*e - 1.0;
        y = (((sy*sy*4.0 - 3.0)*y*cz*d/6.0 + x)*d/4.0 - cz)*sy*d + tu;
    }while (fabs(y-c) > (TOL*y));

    *baz  = su*sy - cu*cy*cf;
    c     = r*sqrt(sa*sa + (*baz)*(*baz));
    d     = su*cy + cu*sy*cf;
    *lat2 = atan2(d,c);
    c     = cu*cy - su*sy*cf;
    x     = atan2(sy*sf, c);
    c     = ((-3.0*c2a + 4.0)*f + 4.0)*c2a*f/16.0;
    d     = ((e*cy*c + cz)*sy*c + y)*sa;
    *lon2 = (1.0 - c)*d*f - x + glon1;
    if ( fabs(*lon2) > PI ) *lon2 = *lon2 - sign(TWOPI,*lon2);
    *lon2 = -1.0*(*lon2);
    *baz  = atan2(-sa, *baz);
    if (*baz < 0.0) *baz = *baz + TWOPI;
    return;
}
void gllinv (const double a, const double f, 
             double lat1, double lon1, 
             double lat2, double lon2, 
             double *s, double *faz, double *baz)
/*++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++
C      Geodesic long-line ( iterative ) inverse solution after T. Vincenty
C      Modified Rainsford's methode with Helmert's elliptical terms
C      Effective in any azimuth and at any distance short of antipodal
C
C      References: (1) Survey Review, No. 176, 1975, pp. 88-93
C                  (2) Survey Review, No. 180, 1976, p.  294
C
C      A       Semi-Major Axis of the reference ellipsoide
C      FINV    Flattening
C      Lat/Lon in radians, positive North & East
C      Az      in radians clockwise from North
C      Geodesic distance in same unit as A
C
C      Programmed for VAX-11/780 by L. Pfeifer, DMA/GSS
C      Converted to C by AEO August 2004
       Testing: September 2007 by Lars Koren Nesheim and Arne Edmund Ofstad
C+++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++++*/
{
    double        glon1, glon2, r, tu1, tu2, cu1, su1, x, sx, cx, sy, cy, y,
                   sa, c2a, cz, e, c, d, cu2;
    const double PI    = 3.1415926535897932380,
                  TWOPI = PI+PI,
                  TOL   = 0.3E-20;
    glon1 = -lon1;
    glon2 = -lon2;
    r = 1.0 - f;
    tu1 = tan(lat1)*r;
    tu2 = tan(lat2)*r;
    cu1 = 1.0 / sqrt(tu1*tu1 + 1.0);
    su1 = cu1*tu1;
    cu2 = 1.0/sqrt(tu2*tu2 + 1.0);
    *s   = cu2*cu1;
    *baz = (*s)*tu2;
    *faz = (*baz)*tu1;
    x    = glon2 - glon1;
    do {
        sx = sin(x);
        cx = cos(x);
        tu1 = cu2*sx;
        tu2 = -su1*cu2*cx + (*baz);
        sy  = sqrt(tu1*tu1 + tu2*tu2);
        cy  = (*s)*cx + (*faz);
        y   = atan2(sy, cy);
        sa  = (*s)*sx/sy;
        c2a = -sa*sa + 1.0;
        cz  = (*faz)*2.0;
        if (c2a > 0.0) cz = -cz/c2a + cy;
        e   = cz*cz*2.0 - 1.0;
        c   = ((-3.0*c2a + 4.0)*f + 4.0)*c2a*f/16.0;
        d = x;
        x = ((e*cy*c + cz)*sy*c + y)*sa;
        x = (1.0 - c)*x*f + glon2 - glon1;
    }while(fabs(d - x) > TOL*y);
    *faz = atan2(-tu1, tu2);
    if ( (*faz) < 0.0 ) (*faz) += TWOPI;
    *baz = atan2(cu1*sx, su1*cu2 - (*baz)*cx);
    if ( (*baz) < 0.0 ) (*baz) += TWOPI;
    x = sqrt((1.0/r/r - 1.0)*c2a + 1.0) + 1.0;
    x = (x - 2.0) / x;
    c = 1.0 - x;
    c = (x*x/4.0 + 1.0)/c;
    d = (0.375*x*x - 1.0) * x;
    x = e*cy;
    *s = ((((sy*sy*4.0 - 3.0)*(1.0 - e - e)*cz*d/6.0 - x)*d/4.0 + cz)*sy*d + y)*c*a*r;
    return;
}

