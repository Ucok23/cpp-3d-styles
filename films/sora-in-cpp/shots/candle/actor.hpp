#pragma once
#define CANDLE_ACTOR
#include "face.hpp"
#include "body.hpp"
inline void act(Plate& e){
 Face face(e);
 Body body(e);
 if(e.q>=2&&!e.shadowOnly){face.draw();body.draw();}
 else {body.draw();face.draw();}
}
