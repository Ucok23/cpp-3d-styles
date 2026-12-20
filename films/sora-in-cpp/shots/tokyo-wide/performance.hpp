#pragma once
#include "optics.hpp"
// Two takes, at 30. The cut is on the first frame of the new pose.
struct Performance {
    float t, frame;
    bool close;
    float scale,headTurn,headLift,headCant,openness,phase,swivel;
    float grade,throwBack,turnRate;
    float weight,impact,fling;
    Mat head,torso;
    Camera cam;
    static float stride(float t){
        // Heel contacts. Even phase is the camera-left boot.
        static const float steps[]={-.42f,.68f,1.68f,3.14f,4.01f,5.12f,6.01f,7.25f,8.45f,9.37f,10.22f,11.16f,11.96f,12.6267f,13.412f,14.365f,15.352f,16.367f,17.17f,17.95f,18.64f,19.46f,20.11f,20.63f,21.52f,22.53f,23.47f,24.56f,25.18f,25.76f,26.36f,27.04f,27.81f,28.42f,29.09f,29.65f,30.25f,30.94f,31.65f,32.3f,32.97f,33.59f,34.23f,34.91f,35.52f,36.16f,36.88f};
        int i=0;while(i+2<(int)size(steps)&&steps[i+1]<t)i++;
        float duration=steps[i+1]-steps[i];
        float u=(t-steps[i])/duration;
        u-=.158f*smooth(1.08f,1.49f,duration)*sinf(clamp01(u)*PI);
        // Ease off the ground a little faster than the return to contact.
        u+=.009f*sinf(clamp01(u)*TAU)-.017f*sq(sinf(clamp01(u)*PI));
        return i-1+u;
    }
    Camera portraitOptic()const{
        auto c=cam;
        if(!close){
            V a=head(0,0,104),q=cam.project(a);
            float ratio=1.056f+.048f*smooth(15,27,t);
            c.lens*=ratio;
            c.sx=q.x+(cam.sx-q.x)*ratio;c.sy=q.y+(cam.sy-q.y)*ratio;
        }
        return c;
    }
    explicit Performance(float frame):t(frame/30.f),frame(frame),close(frame>=1097.5f){
        // Camera aim keyed to the bridge, millimetre scale, head yaw, pitch, roll.
        static const float wide[][7]={
            {0,476,144,.196f,-10,3,0},{.5,462,143,.199f,-12,3,1},{1,446,144,.201f,-10,2,1},
            {1.5,433,138,.201f,-9,3,0},{2,421,141,.201f,-8,1,0},{2.5,419,131,.204f,-13,4,-1},
            {3,420,136,.209f,-9,4,3},{3.5,423,131,.211f,-14,3,3},{4,437,132,.216f,-9,2,0},
            {4.5,450,132,.221f,-10,2,-2},{5,455,131,.225f,-11,2,1},{5.5,457,136,.225f,-12,1,1},
            {6,464,134,.228f,-10,1,0},{6.5,468,139,.232f,-9,1,0},{7,466,134,.24f,-9,2,1},
            {7.5,465,143,.241f,-6,-4,1},{8,468,134,.24f,-4,-4,2},{8.5,469,138,.244f,0,-3,0},
            {9,472,134,.244f,0,-2,0},{9.5,474,118,.246f,-3,2,0},{10,470,121,.247f,-3,4,0},
            {10.5,466,121,.245f,-10,5,0},{11,458,129,.243f,-21,3,1},{11.5,455,130,.234f,-34,1,-1},
            {12,445,126,.229f,-46,0,-1},{12.5,444,130,.227f,-47,1,0},{13,446,123,.228f,-33,2,2},
            {13.5,442,130,.229f,-25,2,1},{14,442,126,.227f,-24,3,0},{14.5,442,130,.227f,-26,2,0},
            {15,446,122,.23f,-22,4,1},{15.5,446,130,.229f,-20,3,1},{16,440,126,.232f,-21,2,1},
            {16.5,440,120,.237f,-24,4,2},{17,440,119,.237f,-24,4,2},{17.5,439,118,.239f,-17,4,1},
            {18,437,128,.239f,-16,3,1},{18.5,440,121,.241f,-17,4,1},{19,445,125,.24f,-18,5,0},
            {19.5,452,124,.242f,-19,6,0},{20,454,115,.251f,-16,6,0},{20.5,458,120,.249f,-15,4,1},
            {21,465,105,.263f,-14,7,2},{21.5,464,110,.264f,-11,7,1},{22,466,97,.274f,-12,6,1},
            {22.5,460,93,.278f,-10,6,1},{23,458,82,.29f,-8,8,2},{23.5,466,91,.297f,9,8,0},
            {24,472,74,.312f,30,7,-7},{24.5,472,95,.321f,21,-3,-4},{25,455,90,.327f,0,-6,0},
            {25.5,439,100,.334f,-12,-7,-1},{26,435,84,.329f,-20,-5,1},{26.5,443,98,.329f,-18,-5,0},
            {27,451,84,.33f,-17,-2,1},{27.5,464,95,.329f,-19,0,1},{28,459,86,.327f,-21,1,1},
            {28.5,460,101,.327f,-19,-1,0},{29,459,85,.327f,-20,1,1},{29.5,459,99,.328f,-18,0,1},
            {30,451,86,.328f,-23,2,2},{30.5,444,106,.321f,-31,0,4},{31,428,88,.33f,-47,1,3},
            {31.5,414,97,.33f,-58,1,2},{32,403,85,.33f,-61,1,2},{32.5,398,90,.33f,-64,1,3},
            {33,396,85,.331f,-62,2,1},{33.5,403,87,.334f,-60,3,1},{34,408,98,.335f,-56,2,0},
            {34.5,417,83,.334f,-51,3,1},{35,436,97,.33f,-27,1,0},{35.5,455,89,.325f,-9,1,1},
            {36,460,100,.314f,-4,-1,0},{36.2,454,106,.317f,-2,-2,1},{36.57,454,96,.315f,0,-2,0}
        };
        // Portrait camera, coordinates in the 480x270 composition.
        static const float portrait[][8]={
            {36.6,223.8f,169.7f,1.346f,-46.4f,-15.2f,-6.9f,0.00f},
            {37.1,221.6f,154.1f,1.301f,-47.0f,-13.9f,-5.0f,0.00f},
            {37.6,205.9f,137.8f,1.279f,-44.5f,-6.4f,-2.4f,0.00f},
            {38.1,191.1f,101.9f,1.289f,-43.5f,-2.6f,-3.4f,0.00f},
            {38.6,195.1f,88.8f,1.266f,-43.3f,-3.4f,-3.6f,0.00f},
            {39.1,192.5f,103.5f,1.318f,-40.6f,-4.1f,-4.3f,0.00f},
            {39.6,172.7f,123.3f,1.428f,-42.9f,-4.8f,-3.3f,0.00f},
            {40.1,153.9f,107.2f,1.518f,-44.8f,-1.0f,-1.1f,0.05f},
            {40.6,128.5f,82.7f,1.592f,-47.6f,1.4f,0.7f,0.32f},
            {41.1,131.6f,111.8f,1.547f,-43.4f,-1.7f,-2.6f,0.66f},
            {41.6,162.0f,82.9f,1.549f,-33.7f,7.4f,-1.0f,0.92f},
            {42.1,202.0f,89.0f,1.365f,-19.3f,2.6f,-1.0f,1.00f},
            {42.6,223.5f,80.6f,1.212f,-14.5f,2.3f,2.1f,0.62f},
            {43.1,225.3f,90.7f,1.084f,-14.3f,-1.1f,0.1f,0.73f},
            {43.6,235.5f,109.8f,1.067f,-11.8f,-0.4f,-3.1f,0.81f},
            {44.1,244.6f,92.5f,1.060f,-21.1f,-1.7f,-3.1f,0.61f},
            {44.6,241.0f,88.9f,1.088f,-39.2f,-0.3f,-0.8f,0.43f},
            {45.1,198.0f,92.0f,1.173f,-60.1f,1.2f,-1.7f,0.44f},
            {45.6,149.7f,74.3f,1.284f,-77.9f,3.2f,-0.5f,0.54f},
            {46.1,136.0f,91.2f,1.362f,-81.6f,-1.0f,-2.6f,0.40f},
            {46.6,164.4f,105.1f,1.421f,-76.1f,1.1f,0.8f,0.30f},
            {47.1,185.0f,67.0f,1.470f,-73.2f,2.7f,2.4f,0.38f},
            {47.6,165.5f,30.5f,1.444f,-72.4f,5.4f,3.9f,0.44f},
            {48.1,123.4f,27.9f,1.430f,-72.8f,6.2f,4.0f,0.25f},
            {48.6,82.6f,47.4f,1.467f,-72.1f,7.2f,3.4f,0.16f},
            {49.1,70.9f,81.6f,1.523f,-60.0f,1.0f,-1.4f,0.25f},
            {49.6,81.1f,98.8f,1.549f,-43.1f,-1.7f,-2.1f,0.26f},
            {50.1,146.7f,81.0f,1.545f,-12.2f,3.9f,-0.2f,0.22f},
            {50.6,225.5f,91.8f,1.605f,1.6f,3.5f,-2.5f,0.17f},
            {51.1,268.8f,84.9f,1.535f,-1.9f,0.5f,1.0f,0.31f},
            {51.6,248.6f,94.1f,1.377f,-3.4f,1.4f,0.2f,0.33f},
            {52.1,303.6f,62.9f,1.092f,26.7f,8.9f,-4.4f,0.46f},
            {52.6,343.2f,68.8f,0.835f,35.1f,5.0f,-0.0f,0.44f},
            {53.1,350.8f,25.6f,0.680f,11.0f,4.3f,0.7f,0.28f},
            {53.6,292.8f,37.8f,0.628f,-27.2f,5.3f,0.5f,0.52f},
            {54.1,259.7f,63.4f,0.611f,-47.0f,1.9f,-0.5f,0.46f},
            {54.6,229.0f,80.3f,0.576f,-66.9f,0.7f,-0.2f,0.35f},
            {55.1,224.7f,82.5f,0.542f,-87.9f,-0.0f,0.2f,0.35f},
            {55.6,241.3f,77.9f,0.535f,-103.2f,-0.1f,-0.7f,0.20f},
            {56.1,255.3f,49.0f,0.507f,-104.7f,1.1f,-0.3f,0.25f},
            {56.6,264.3f,19.5f,0.477f,-91.3f,2.0f,1.6f,0.30f},
            {57.1,268,-17,.459f,-73,2,1,.23f},
            {57.6,279,-40,.446f,-64,0,1,.24f},{58.1,286,-48,.435f,-58,0,1,.22f},
            {58.6,284,-55,.425f,-51,1,0,.25f},{59.1,283,-31,.405f,-47,1,0,.31f},
            {59.6,268,-17,.397f,-49,1,0,.4f},{59.9667,224,14,.39f,-51,2,0,.35f}
        };
        float ax,ay;
        if(close){
            auto p=track(t,portrait);ax=2*p[0];ay=2*p[1];scale=p[2]*2;
            headTurn=p[3];headLift=p[4];headCant=p[5];openness=p[6];
            turnRate=(track(t+.06f,portrait)[3]-track(t-.06f,portrait)[3])/.12f;
            // Smaller camera accelerations visible during the pivot. Coordinates are
            // in the same 480-wide view as the main bridge and jaw measurements.
            static constexpr float beats[][3]={
              {1098,0,0},{1104,1.4f,-.69f},{1110,0,0},{1122,1,3},{1128,0,0},
              {1140,-.6f,.91f},{1146,.46f,-1.63f},{1158,.44f,.37f},{1164,.06f,-1.12f},
              {1173,-.41f,-.2f},{1185,.1f,.2f},{1194,.61f,5.93f},{1202,-.13f,1.9f},
              {1212,.4f,-5},{1218,.38f,-.58f},{1224,.2f,2.3f},{1236,-.53f,-.7f},
              {1242,1.42f,1.66f},{1248,0,.61f},{1254,-1,-1.7f},{1260,-1.65f,-.31f},
              {1267,-.09f,1.13f},{1278,0,0},{1290,.46f,-.83f},{1299,1.12f,1.2f},
              {1307,.44f,0},{1314,-1.82f,-2.36f},{1322,.2f,-1.11f},{1332,3.1f,1.77f},
              {1338,.21f,.09f},{1344,-1.1f,-.33f},{1350,.43f,.72f},{1361,.13f,-3.14f},
              {1368,0,0},{1374,-1.9f,-1.6f},{1380,.04f,-.1f},{1389,.61f,8.23f},
              {1395,-2.1f,4.2f},{1403,2.81f,-1.72f},{1410,1.1f,1.86f},{1419,-.35f,-2.83f},
              {1428,.34f,0},{1438,-.53f,-1.22f},{1448,-.39f,.37f},{1458,0,.35f},
              {1466,-1.35f,-.72f},{1475,2.51f,3.54f},{1481,2.3f,4.29f},{1488,-.36f,-1.11f},
              {1494,-2.36f,-4.17f},{1500,1.64f,.32f},{1506,1.2f,2.14f},{1512,-3.85f,.87f},
              {1518,-.95f,1.14f},{1524,2.85f,-.33f},{1533,0,0},{1542,5.16f,.49f},
              {1549,-1.3f,-1.24f},{1555,-5.17f,-7.71f},{1561,.14f,-6.82f},{1568,-2.62f,7.81f},
              {1572,-5.43f,8.37f},{1578,0,0},{1584,8.64f,-5.15f},{1590,4.91f,-1.26f},
              {1596,-4.8f,1.7f},{1602,-4.7f,.21f},{1608,0,0},{1620,1.65f,.6f},{1629,-.37f,1.1f},
              {1640,-1.4f,-1.12f},{1653,.53f,.52f},{1662,-1.18f,-.8f},{1674,1.22f,.02f},{1698,0,0}};
            auto b=track(frame,beats);ax+=2*b[0];ay+=2*b[1];
            // At the end of the frontal hold the earrings swing free before the
            // shoulder follows. A 15-Hz survey of hinges, earrings and mouth gives
            // the corrections to aim, focal scale, yaw, lift and roll below.
            static constexpr float pivot[][7]={
              {1540,0,0,0,0,0,0},{1545,.21f,.25f,.001f,1.6f,.1f,.41f},
              {1548,.14f,-.12f,.004f,2.2f,.11f,.81f},
              {1550,-1.37f,-1.74f,.013f,.1f,.12f,1.19f},
              {1552,-2.33f,-2.14f,.005f,-2.81f,-.51f,.84f},
              {1554,-1.18f,-1.46f,-.009f,-5.08f,-.24f,-.17f},
              {1556,1.73f,-1.39f,-.007f,-5.71f,.35f,-.81f},
              {1558,2.03f,-.21f,-.008f,-5.93f,.18f,-1.42f},
              {1560,.66f,.36f,-.013f,-6.05f,.71f,-1.52f},
              {1562,-.54f,2.21f,-.021f,-6.24f,1.34f,-1.43f},
              {1564,-1.67f,2.69f,-.019f,-6.29f,2.22f,-1.62f},
              {1566,-2.7f,2.12f,-.013f,-5.97f,2.87f,-1.73f},
              {1568,-3.7f,1.62f,-.006f,-5.33f,2.97f,-1.63f},
              {1572,-3.62f,.73f,-.003f,-2.31f,1.73f,-1.1f},
              {1577,-1.67f,-.12f,0,.14f,.21f,-.21f},{1583,0,0,0,0,0,0}};
            if(frame>1538&&frame<1586){
                auto q=track(frame,pivot);
                ax+=2*q[0];ay+=2*q[1];scale+=2*q[2];
                headTurn+=q[3];headLift+=q[4];headCant+=q[5];
                turnRate+=(track(frame+1.8f,pivot)[3]-track(frame-1.8f,pivot)[3])/.12f;
                // The hoops trail the head. Recover the quicker turn of the cheek
                // and tip the chin up as the nearer hinge swings into the light.
                auto lead=[](float f){return 4.3f*g((f-1561.f)/4.65f);};
                float yawLead=lead(frame),liftLead=2.95f*g((frame-1557.55f)/5.7f);
                headTurn+=yawLead;headLift+=liftLead;
                ax-=2.02f*yawLead;ay+=2.22f*liftLead;
                turnRate+=(lead(frame+1.8f)-lead(frame-1.8f))/.12f;
            }
            headTurn+=1.48f*g((frame-1242)*.061f)-1.61f*g((frame-1391)*.121f);
            ay+=15.1f*g((t-58.92f)/.58f);
            float down=smooth(56.61f,58.35f,t)*smooth(60.31f,59.f,t);
            ax+=29.8f*down;headTurn-=26*down;
            headLift+=.34f*sinf(t*6.67f)+.26f*sinf(t*4.1f)-.32f*cosf(t*3.11f);
            headCant+=.31f*cosf(t*4.7f)+.21f*sinf(6.28f*t);
        }else{
            auto p=track(t,wide);ax=p[0];ay=p[1];scale=p[2];
            headTurn=p[3];headLift=p[4];headCant=p[5];openness=0;
            turnRate=(track(t+.06f,wide)[3]-track(t-.06f,wide)[3])/.12f;
        }
        // The walk is a little closer to the camera than the head close-up
        // calibration predicts. Keep the foreground foot just above the frame.
        if(!close){scale*=1.048f-.009f*smooth(15.8f,16.9f,t);ay+=1.36f;}
        phase=PI*stride(t);
        impact=cosf(2*phase-.37f);
        weight=sinf(phase+.36f);
        fling=sinf(phase-.73f);
        if(!close){
            // A small opposite head correction during the weight transfer. The
            // shoulder continues to rotate while her gaze stays on the crossing.
            float gain=.61f+.42f*smooth(4,22,t);
            ax+=gain*(1.9f*sinf(phase+.62f)+.73f*sinf(2*phase+.74f)+.41f*sinf(t*6.28f));
            ay+=gain*(1.76f*sinf(2*phase-.4f)+.73f*sinf(4*phase+.42f))-
                3.36f*g((t-25)*.52f);
            ax-=2.43f*sinf(phase+.15f);
            ay+=1.56f*impact;
            headTurn+=1.22f*weight+.64f*sinf(3.24f*t)+.55f*impact;
            headCant+=.65f*sinf(phase-.11f)+.42f*cosf(3.74f*t);
            headLift+=.76f*impact+.35f*sinf(2.4f*t);
        }
        throwBack=smooth(50,54,t);
        grade=smooth(7,27,t);
        swivel=close?(-4-4*sinf(t*3)+7*g((t-52.5f)*1.5f)-32*smooth(54,58.3f,t))
                    :-1+6.27f*sinf(phase-1.37f)-1.63f*sinf(2.19f*t)+3.4f*g((t-24)/1.2f);
        head=roll(headCant)*yaw(headTurn)*pitch(headLift);
        float load=-1.77f*cosf(phase-.22f)+.69f*sinf(2*phase)+.43f*sinf(t*2.3f);
        load+=2.81f*g((t-25)/.43f)-1.18f*g((t-23)/.8f);
        torso=yaw(swivel)*roll(close?(-3.f*g((t-58)*.44f)-4.27f*smooth(56,58.5f,t)+.81f*sinf(t*5.34f)):load);
        if(!close)torso.o={-13.7f*weight+5.3f*sinf(2.1f*t)-21.8f*g((t-24)/.68f),
                           -4.32f*impact+2.61f*sinf(t*2.86f),-7.8f*fling};
        if(close)torso.o={17*throwBack+41*smooth(55,58,t)+10*smooth(56,58.3f,t),15*throwBack,0};
        if(close){
            // Reframing across the last three-quarter view. The lower face
            // disappears above the sensor as the near shoulder rises.
            static constexpr float settling[][3]={
                {1743,0,0},{1758,0,0},{1773,-3,-10},{1788,-8,-21},{1794,1,-40},{1798,25,-65}};
            auto crop=track(frame,settling);ax+=crop[0];ay+=crop[1];
            // The breastbone, two shoulder seams and collar corner constrain
            // the body's path independently of the camera and jaw tracking.
            static constexpr float upper[][5]={
                {1488,0,0,0,0},{1512,.3f,-1,1,0},{1530,-.4f,-4,1.1f,-1.5f},
                {1548,-1.5f,-5,1.21f,-2.8f},{1554,-1,-3,1.18f,-.84f},
                {1567,-11,-9,2.87f,1.78f},{1576,-14,-11,3.92f,2.28f},
                {1593,-13,-15,5.05f,-2.67f},{1608,-14,-17,4.25f,-3.26f},
                {1623,-12,-9,3.41f,-1.56f},{1638,-1,-8,2.95f,-.48f},
                {1653,9,-6,3.63f,-2.25f},{1668,0,-1,2.58f,-3.65f},
                {1683,1,2,2.73f,-3.4f},{1698,-2,-6,2.39f,-2.13f},
                {1713,-10,-23,3.26f,-3.31f},{1728,-14,-27,3.75f,-1.6f},
                {1743,-17,-16,4.05f,-1.86f},{1758,-5,-11,4.32f,-1.1f},
                {1773,-17,-4,4.28f,-1.4f},{1788,-19,-10,4.36f,-2.1f},
                {1798,-6,-20,4.06f,-1.8f}};
            auto body=track(frame,upper);
            V hinge(0,-153,47),chest=torso(hinge);
            torso=torso*roll(body[2])*yaw(body[3]);
            torso.o=chest-torso.dir(hinge)+V(body[0],body[1],0);
            static constexpr float counterTurn[][3]={
                {1317,0,0},{1350,-8,0},{1368,-8,-2},{1390,-7,0},
                {1411,-8,1},{1440,-13,-3},{1461,-16,-3},{1475,-14,-1},
                {1502,-9,2},{1533,-6,0},{1548,-7,-.6f},{1554,-13,2},
                {1560,-9,3},{1569,-6,2},{1576,-1,1},{1592,5,1},
                {1604,4,0},{1621,5,1},{1649,11,2},{1661,7,0},{1683,0,0}};
            auto lateral=track(frame,counterTurn);
            torso.o+=V(lateral[0],lateral[1],0);
            float rise=smooth(52.5f,55,t);
            torso.o+=V(1.1f*sinf(4.2f*t),1.6f*sinf(5.9f*t-.8f),3.2f*sinf(3.6f*t))*rise;
        }
        V anchor=head(0,0,104);
        cam.lens=close?2150.f:985.f;
        cam.eye.z=cam.lens/scale+anchor.z;
        cam.sx=ax-anchor.x*scale;
        cam.sy=close?ay-10.f:280+39*smooth(0,24,t);
        cam.eye.y=(ay-cam.sy)/scale+anchor.y;
        if(frame>1455&&frame<1638)tiltAndRecoil();
    }
    // The head leads during the quick upward glance. The camera is still
    // backing away when the shoulders catch up. Pin the lower sternum to its
    // own path while the face rotates above it. Screen offsets use the
    // 960-wide view. The hand-set beats follow lip, hinge and collar travel.
    void tiltAndRecoil(){
        //             mouth aim,      yaw, pitch, roll,    chest aim
        static constexpr float lean[][8]={
            {1455,0,0,0,0,0,0,0},
            {1470,-3.6f,-8.2f,.15f,.91f,-.34f,-6,-3},
            {1476,1.7f,-2.3f,.36f,.83f,-.48f,-4,1},
            {1481,3.9f,-.3f,.13f,.38f,-.62f,-3,2},
            {1486,-1.3f,-.6f,-.3f,.15f,-.61f,-2,2},
            {1490,-6.1f,-2.1f,-.41f,.04f,-.57f,-1,2},
            {1496,-3.6f,-4.5f,-.63f,.23f,-.81f,0,3},
            {1500,-4.6f,-3.6f,-.24f,.39f,-1.46f,1,2},
            {1505,-2.5f,-1.2f,.25f,.42f,-1.83f,3,1},
            {1511,1.3f,.3f,.81f,.39f,-1.72f,4,0},
            {1516,2.6f,-.7f,.62f,.11f,-1.42f,6,0},
            {1521,5.7f,1.2f,.15f,-.12f,-1.12f,7,1},
            {1526,5.8f,-1.9f,.11f,-.13f,-.83f,6,2},
            {1531,2.4f,-1.4f,.07f,.01f,-.47f,4,2},
            {1537,2.8f,-1.7f,.29f,.32f,-.38f,3,1},
            {1542,3.8f,-3.4f,.28f,.61f,-.36f,5,1},
            {1546,4.3f,-.4f,.26f,.85f,-.41f,6,0},
            {1548,1.2f,-.3f,.17f,1.13f,-.41f,6,0},
            {1551,-2.9f,-1.8f,.09f,1.62f,-.61f,4,-2},
            {1554,1.3f,-3.4f,.47f,2.11f,-.83f,3,-5},
            {1556,3.6f,-5.7f,1.06f,2.94f,-.81f,2,-5},
            {1559,13.3f,-9.2f,2.61f,3.77f,-.88f,0,1},
            {1562,15.7f,-5.4f,3.24f,4.01f,-.86f,-7,10},
            {1565,14.7f,-2.f,3.7f,3.78f,-.76f,-16,11},
            {1567,12.1f,-2.3f,4.13f,3.48f,-.61f,-17,9},
            {1570,8.6f,-2.7f,4.27f,2.97f,-.59f,-13,8},
            {1573,7.3f,-.9f,3.69f,2.52f,-.53f,-7,11},
            {1576,6.1f,-.49f,3.14f,1.97f,-.58f,-2,9},
            {1581,8.1f,-4.f,2.61f,1.41f,-.53f,5,2},
            {1585,8.11f,-1.68f,2.11f,1.08f,-.53f,-4,5},
            {1589,10.1f,-.16f,1.66f,.89f,-.62f,-10,6},
            {1593,2.4f,-.27f,.91f,.73f,-.46f,-8,5},
            {1598,-5.9f,-2.84f,.41f,.53f,-.25f,-3,2},
            {1600,-6.3f,-2.29f,.19f,.49f,-.17f,-1,1},
            {1604,-1.7f,-1.48f,.11f,.36f,-.08f,4,-1},
            {1609,.91f,.4f,.21f,.29f,.09f,4,0},
            {1614,1.38f,3.6f,.32f,.29f,.28f,2,2},
            {1619,-1.1f,2.96f,.17f,.21f,.13f,-1,3},
            {1638,0,0,0,0,0,0,0}};
        auto timing=track(frame,lean);
        V speaking(.6f,-58.1f,103),sternum(0,-162,74);
        V mouth=cam.project(head(speaking))+V(timing[0],timing[1]);
        V chest=cam.project(torso(sternum))+V(timing[5],timing[6]);
        headTurn+=timing[2];headLift+=timing[3];headCant+=timing[4];
        turnRate+=(track(frame+1.6f,lean)[2]-track(frame-1.6f,lean)[2])*(30.f/3.2f);
        head=roll(headCant)*yaw(headTurn)*pitch(headLift);
        V anchor=head(0,0,104);
        cam.eye.z=cam.lens/scale+anchor.z;
        cam.eye.y=10.f/scale+anchor.y;
        V aim=mouth-cam.project(head(speaking));
        cam.sx+=aim.x;cam.sy+=aim.y;
        V target=cam.project(torso(sternum));
        float gain=1000.f/(target.z*cam.lens);
        torso.o+=V(chest.x-target.x,target.y-chest.y)*gain;
    }
};
