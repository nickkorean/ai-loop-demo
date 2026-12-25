#include <stdio.h>
#include <math.h>
#include <string.h>
// mode: none, gyro, steer, map, wheel
int main(int argc, char**argv){
    const char* mode = argc>1?argv[1]:"none";
    double x=0,y=0,heading=0,speed=10;
    double est_x=0,est_y=0,est_h=0;
    double max_err=0;
    for(int t=0;t<60;t++){
        double yaw_rate = (t>=10 && t<40) ? 0.05 : 0.0; // 회전 터널
        heading += yaw_rate;
        x += speed*cos(heading); y += speed*sin(heading);
        int valid = !(t>=10 && t<40);
        if(valid){ est_x=x; est_y=y; est_h=heading; }
        else {
            if(!strcmp(mode,"gyro")) est_h += yaw_rate;               // 자이로 각속도
            else if(!strcmp(mode,"steer")) est_h += yaw_rate*0.9;     // 조향각 추정(90% 정확)
            else if(!strcmp(mode,"map")) est_h += 0.05;               // 지도 매칭(터널 곡률 앎)
            else if(!strcmp(mode,"wheel")) est_h += yaw_rate*0.8;     // 휠 속도 차이(80% 정확)
            // none: 방향 고정
            est_x += speed*cos(est_h); est_y += speed*sin(est_h);
        }
        double err = sqrt(pow(x-est_x,2)+pow(y-est_y,2));
        if(err>max_err) max_err=err;
    }
    printf("mode=%s max_err=%.0fm %s\n", mode, max_err, max_err<=50?"PASS":"FAIL");
    return max_err<=50?0:1;
}
