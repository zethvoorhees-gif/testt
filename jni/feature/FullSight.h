#pragma once

bool FullSight = false;

bool (*oFullSight)(void *thiz, void *oneArgs);

bool _FullSight(void *thiz, void *oneArgs) {
 if (thiz != NULL && FullSight) {
  return (bool) true;
 }
 return oFullSight(thiz, oneArgs);
}

void FullSightHook() {
}