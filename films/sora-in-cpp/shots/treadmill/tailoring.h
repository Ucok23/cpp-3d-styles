#pragma once
#include "portrait.h"

#include "shirt.h"
#include "hands.h"
#include "pants.h"
#include "shoe.h"

static void runner(Scene& s,const Performance& p){
    size_t start=s.vertex.size();
    s.subject=int(s.face.size());
    Waistband hem;
    shirt(s,p,hem);
    for(int i=0;i<2;++i)armSkin(s,p,i);
    pants(s,p,hem);
    shoes(s,p);
    portrait(s,p);
    for(size_t i=start;i<s.vertex.size();++i)s.vertex[i].p=p.P(s.vertex[i].p);
}
