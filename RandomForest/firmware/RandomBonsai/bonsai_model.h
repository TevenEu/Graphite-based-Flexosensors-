#pragma once
#include <Arduino.h>
// Features: min, max, range, integer mean, total variation, max step.
// Classes: anular, indice, medio, menique, reposo.
static void tree0(const uint32_t *x, float *v) {
  if (x[3] <= 191UL) {
    if (x[0] <= 151UL) {
      v[1] += 1.000000000f;
    } else {
      if (x[0] <= 158UL) {
        v[2] += 0.666666667f;
        v[3] += 0.333333333f;
      } else {
        v[0] += 0.705882353f;
        v[1] += 0.117647059f;
        v[2] += 0.058823529f;
        v[3] += 0.117647059f;
      }
    }
  } else {
    v[4] += 1.000000000f;
  }
}
static void tree1(const uint32_t *x, float *v) {
  if (x[2] <= 4UL) {
    v[4] += 1.000000000f;
  } else {
    if (x[2] <= 24UL) {
      if (x[4] <= 98UL) {
        v[1] += 0.500000000f;
        v[3] += 0.500000000f;
      } else {
        v[3] += 1.000000000f;
      }
    } else {
      if (x[0] <= 158UL) {
        v[1] += 0.428571429f;
        v[2] += 0.571428571f;
      } else {
        v[0] += 0.916666667f;
        v[2] += 0.083333333f;
      }
    }
  }
}
static void tree2(const uint32_t *x, float *v) {
  if (x[3] <= 191UL) {
    if (x[4] <= 115UL) {
      if (x[3] <= 166UL) {
        v[1] += 0.222222222f;
        v[3] += 0.777777778f;
      } else {
        v[0] += 0.500000000f;
        v[1] += 0.166666667f;
        v[2] += 0.250000000f;
        v[3] += 0.083333333f;
      }
    } else {
      if (x[2] <= 40UL) {
        v[0] += 0.230769231f;
        v[1] += 0.692307692f;
        v[3] += 0.076923077f;
      } else {
        v[2] += 1.000000000f;
      }
    }
  } else {
    v[4] += 1.000000000f;
  }
}
static void tree3(const uint32_t *x, float *v) {
  if (x[2] <= 31UL) {
    if (x[0] <= 157UL) {
      v[3] += 1.000000000f;
    } else {
      if (x[2] <= 4UL) {
        v[4] += 1.000000000f;
      } else {
        v[0] += 0.727272727f;
        v[1] += 0.181818182f;
        v[3] += 0.090909091f;
      }
    }
  } else {
    if (x[0] <= 151UL) {
      v[1] += 1.000000000f;
    } else {
      v[2] += 1.000000000f;
    }
  }
}
static void tree4(const uint32_t *x, float *v) {
  if (x[0] <= 178UL) {
    if (x[2] <= 24UL) {
      if (x[0] <= 158UL) {
        v[3] += 1.000000000f;
      } else {
        v[1] += 0.333333333f;
        v[3] += 0.666666667f;
      }
    } else {
      if (x[1] <= 193UL) {
        v[0] += 0.736842105f;
        v[1] += 0.263157895f;
      } else {
        v[2] += 1.000000000f;
      }
    }
  } else {
    v[4] += 1.000000000f;
  }
}
static uint8_t predictBonsai(const uint32_t *x) {
  float v[5]={0};
  tree0(x,v);
  tree1(x,v);
  tree2(x,v);
  tree3(x,v);
  tree4(x,v);
  uint8_t best=0; for(uint8_t i=1;i<5;i++) if(v[i]>v[best]) best=i; return best;
}
