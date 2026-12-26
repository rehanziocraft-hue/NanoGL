#include "nanogl/frontend_abi.h"
#include <cassert>
int main(){
 assert(nanogl_frontend_abi_version()==NANOGL_FRONTEND_ABI_VERSION);
 auto*c=nanogl_context_create(4);assert(c);
 assert(nanogl_state_use_program(c,0)==1);assert(nanogl_state_use_program(c,0)==0);
 assert(nanogl_state_bind_texture(c,4,9)==-1);\n assert(nanogl_state_active_texture(c,4)==-1);assert(nanogl_state_viewport(c,0,0,-1,10)==-1);
 assert(nanogl_state_blend_enabled(c,2)==-1);
 uint32_t name=0,backend=0;assert(nanogl_object_register(c,NANOGL_OBJECT_BUFFER,77,&name)==1);
 assert(name!=77);assert(nanogl_object_resolve(c,NANOGL_OBJECT_BUFFER,name,&backend)==1&&backend==77);
 assert(nanogl_object_resolve(c,NANOGL_OBJECT_TEXTURE,name,&backend)==0);
 nanogl_context_on_context_lost(c);assert(nanogl_object_resolve(c,NANOGL_OBJECT_BUFFER,name,&backend)==0);
 uint32_t next=0;assert(nanogl_object_register(c,NANOGL_OBJECT_BUFFER,88,&next)==1&&next!=name);
 assert(nanogl_object_delete(c,NANOGL_OBJECT_BUFFER,next)==1);nanogl_context_destroy(c);
 assert(nanogl_state_use_program(nullptr,1)==-1);
}
