//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>
#include<sys/stat.h>

typedef struct 
{
    char name[256];
    time_t mtime;  //time_t mtime：时间类型，本质是整数，记录从1970-01-01到文件修改时刻的秒数
} DirEntry;

static int cmp_filetime(const void *a,const void *b);  
void list_dir_time(const char *dirpath, int show_time);

int main(int argc , char *argv[])
{
    int show_time=0;  
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)
    {
        if(strcmp(argv[1],"-t")==0)
            show_time=1;  //打开开关，要按时间顺序打印
        {
            if(argc==3)
                target_dir = argv[2];  //转换目录
        }
    }
    else
        target_dir = argv[1];  //如果第一个参数不是-t

    list_dir_time(target_dir,show_time);
    return 0;
}

static int cmp_filetime(const void *a,const void *b)
{
    const DirEntry *s1=(const DirEntry *)a;
    const DirEntry *s2=(const DirEntry *)b;
    if(s1->mtime > s2->mtime)
        return -1;
    else if(s1->mtime < s2->mtime)
        return 1;
    else
        return 0;
}

void list_dir_time(const char *dirpath, int show_time)
{
    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct dirent *entry;  //结构体指针，访问成员时用-> 。
    struct stat st;
    char fullpath[1024];
    DirEntry files[1024];  //结构体数组？结构体变量，访问成员时用. 。
    int count=0;  //记录读到多少个文件

    while((entry=readdir(dir)) != NULL)
    {
        if(entry->d_name[0]=='.')  //默认不打印隐藏文件
        {
            continue;
        }
        else
        {
            snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
            if(stat(fullpath,&st)==-1)
            {
                perror("stat");
                continue;
            }
        }
        strcpy(files[count].name,entry->d_name);
        files[count].mtime=st.st_mtime;
        count++;
    }

    closedir(dir);

    if(show_time==1)
    {
        qsort(files,count,sizeof(DirEntry),cmp_filetime);
    }
    for(int i=0;i<count;i++)
    {
        printf("%s   ",files[i].name);
    }

    printf("\n");
    
}