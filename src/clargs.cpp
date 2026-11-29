#include "clargs/clargs.h"
#include <iostream>

Clargs::Clargs() {}

Clargs& Clargs::AddCommand(Command &command) {
  return *this;
}

void Clargs::Parse(int /* argc */, char ** /*argv[]*/) {
  
}
