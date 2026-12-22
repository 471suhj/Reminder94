#ifndef CORE__SESSION_H
#define CORE__SESSION_H

namespace session {

void prepareForAppTermination();

void* getLastAccessedWindow();
void setLastAccessedWindow(void* val);

} // namespace session

#endif