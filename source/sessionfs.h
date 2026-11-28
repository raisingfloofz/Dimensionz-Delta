/* In-memory files: emulator save states preserve this session, not cartridge saves. */
#include <stdarg.h>
typedef struct {char name[96]; unsigned char *data; size_t len,cap;} DZFile;
typedef struct {DZFile *f; size_t pos;} DZStream;
static DZFile dzfiles[210];
static DZFile *dzfind(const char *p){for(int i=0;i<210;i++)if(dzfiles[i].name[0]&&!strcmp(dzfiles[i].name,p))return &dzfiles[i];return NULL;}
static DZStream *dzopen(const char *p,const char *m){DZFile *f=dzfind(p);if(!f&&m[0]!='r'){for(int i=0;i<210;i++)if(!dzfiles[i].name[0]){f=&dzfiles[i];snprintf(f->name,sizeof f->name,"%s",p);break;}}if(!f)return NULL;DZStream *s=malloc(sizeof *s);if(!s)return NULL;if(m[0]=='w')f->len=0;s->f=f;s->pos=m[0]=='a'?f->len:0;return s;}
static size_t dzwrite(const void *p,size_t z,size_t n,DZStream *s){if(!z||!n)return 0;size_t end=s->pos+z*n;if(end>s->f->cap){size_t cap=end+256;void *q=realloc(s->f->data,cap);if(!q)return 0;s->f->data=q;s->f->cap=cap;}memcpy(s->f->data+s->pos,p,z*n);s->pos=end;if(end>s->f->len)s->f->len=end;return n;}
static size_t dzread(void *p,size_t z,size_t n,DZStream *s){if(!z)return 0;size_t avail=(s->f->len-s->pos)/z;if(n>avail)n=avail;if(n)memcpy(p,s->f->data+s->pos,n*z);s->pos+=n*z;return n;}
static int dzclose(DZStream *s){free(s);return 0;}
static char *dzgets(char *p,int n,DZStream *s){if(n<2||s->pos>=s->f->len)return NULL;int i=0;while(i<n-1&&s->pos<s->f->len){char c=s->f->data[s->pos++];p[i++]=c;if(c=='\n')break;}p[i]=0;return p;}
static int dzprintf(DZStream *s,const char *fmt,...){char b[512];va_list a;va_start(a,fmt);int n=vsnprintf(b,sizeof b,fmt,a);va_end(a);if(n<0||n>=sizeof b)return -1;return dzwrite(b,1,n,s)==(size_t)n?n:-1;}
static int dzremove(const char *p){DZFile *f=dzfind(p);if(!f)return -1;free(f->data);memset(f,0,sizeof *f);return 0;}
static int dzrename(const char *a,const char *b){DZFile *f=dzfind(a);if(!f)return -1;if(!strcmp(a,b))return 0;dzremove(b);snprintf(f->name,sizeof f->name,"%s",b);return 0;}
#define FILE DZStream
#define fopen dzopen
#define fclose dzclose
#define fwrite dzwrite
#define fread dzread
#define fgets dzgets
#define fprintf dzprintf
#define remove dzremove
#define rename dzrename
#define mkdir(p,m) (0)
