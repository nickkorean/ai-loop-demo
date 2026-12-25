#include <stdio.h>
#include <math.h>
// 합성 GNSS 시뮬레이션: 터널 구간에서 신호 끊김과 DR 전파
typedef struct { double x, y; double heading; double speed; } Vehicle;
typedef struct { double x, y; int valid; double cn0; } GnssFix;

GnssFix read_gnss(Vehicle v, int t) {
    GnssFix f;
    if (t >= 10 && t < 40) { // 터널 30초
        f.valid = 0; f.cn0 = 0; f.x = 0; f.y = 0;
    } else {
        f.valid = 1; f.cn0 = 42.0; f.x = v.x; f.y = v.y;
    }
    return f;
}

int main() {
    Vehicle v = {0, 0, 0, 10}; // 10 m/s 동쪽
    double est_x = 0, est_y = 0;
    for (int t = 0; t < 60; t++) {
        v.x += v.speed;
        GnssFix f = read_gnss(v, t);
        if (f.valid) { est_x = f.x; est_y = f.y; } 
        else { est_x += v.speed * cos(v.heading); est_y += v.speed * sin(v.heading); }
        // BUG: 신호 끊김 시 DR 전파 없음, 마지막 위치 고정
        double err = fabs(v.x - est_x);
        if (t % 10 == 0)
            printf("t=%2d true=%.0f est=%.0f err=%.0fm cn0=%.0f quality=%s\n", t, v.x, est_x, err, f.cn0, f.valid?"GNSS":"DR");
    }
    return 0;
}
