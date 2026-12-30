#include <stdio.h>
#include <math.h>
#include <windows.h>

//by how much should the thetha should change to form a circle figure per iteration
const float thetha_spacing = 0.02;

//by how much should the circle rotate around the axis per iteration
const float phi_spacing = 0.02;

/*
    r1=radius of one circle (cross sectional)
    r2=distance from the axis to the centre of the circle 
    k2=distance from viewer to the actual object
*/
const float r1=1;
const float r2=2;
const float k2=14;

/*
k1=distance from viewer to the screen
*/
const float k1 = 100*k2*3/(8*(r1+r2));

/*fxn for actual display of the spinning object
  a and b = angles which will make the donut rotate among 2 arbitary axes
*/
void render_frame(float a,float b){
 
    float cosa = cos(a),sina = sin(a);
    float cosb = cos(b),sinb = sin(b);

    char output[100][90];
    for(int i = 0; i < 100; i++){
        for(int j = 0; j < 90; j++) output[i][j] = ' '; //initially intialising everything to blank character
    }

    float zbuffer[100][90] = {0}; //used for identifying which character should appear if 2 or more overlap

    //thetha=angle that goes around the cross sectional cirlce
    for(float thetha = 0;thetha <= 6.28;thetha += thetha_spacing){
        float cos0 = cos(thetha),sin0 = sin(thetha);

        //phi=angle that makes the donut to rotate around a axis other than a and b
        for(float phi = 0;phi <= 6.28;phi += phi_spacing){
            float cosphi = cos(phi),sinphi = sin(phi);

            //x,y coordinates of the circle(cross sectional)
            float circlex= r2 + r1*cos0;
            float circley= r1*sin0;

            //final x,y,z coordinates after rotation
            float x = circlex*(cosb*cosphi + sina*sinb*sinphi) - circley*cosa*sinb;
            float y = circlex*(cosphi*sinb - cosb*sina*sinphi) + circley*cosa*cosb;
            float z = k2 + cosa*sinphi*circlex + circley*sina;

            //help in calculation of z buffer
            float ooz = 1/z;

            //projections of each point on the 3d object on a 2d plane
            int x_proj = (int)(100/2 + k1*ooz*x);
            int y_proj = (int)(90/2 - k1*ooz*y);

            //resolution of each character
            float res = cosphi*cos0*sinb - cosa*cos0*sinphi - sina*sin0 + cosb*(cosa*sin0 - cos0*sina*sinphi);

            if (x_proj >= 0 && x_proj < 100 && y_proj >= 0 && y_proj < 90) {

                if (res > 0 && ooz > zbuffer[x_proj][y_proj]) {
                    zbuffer[x_proj][y_proj] = ooz;

                    int res_index = (int)(res * 8);

                    if (res_index > 11) res_index = 11;

                    output[x_proj][y_proj] = ".,-~:;=!*#$@"[res_index];

                }
            }
        }
    }
    
    printf("\x1b[2H");
    //to print the characters
    for(int j = 0; j < 90 ; j++){
        for(int i = 0; i < 100 ; i++){
            putchar(output[i][j]);
        }
        putchar('\n');
    }
}

int main(){
    
    float a = 0,b = 0;

    while(1){

        render_frame(a,b);

        a += 0.02;
        b += 0.06;

        fflush(stdout);
        Sleep(30);

    }

}