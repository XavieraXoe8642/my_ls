//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>

void list_dir_inode(const char *dirpath, int show_inode);

int main(int argc , char *argv[])
{
    int show_inode=0;  //作为开关，判断要不要打印文件的inode号
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)
    {
        if(strcmp(argv[1],"-i")==0)
            show_inode=1;  //打开开关，要打印文件的inode号
        if(argc==3)
            target_dir = argv[2];  //转换目录
    }
    
    list_dir_inode(target_dir,show_inode);
    return 0;
}

void list_dir_inode(const char *dirpath, int show_inode)
{
    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct dirent *entry;

    while((entry=readdir(dir)) != NULL)
    {
        if(entry->d_name[0]=='.')  //默认不打印隐藏文件
        {
            continue;
        }
        else
        {
            if(show_inode==1)  
                printf("%lu %s   ",entry->d_ino, entry->d_name);
            else
                printf("%s   ",entry->d_name);
        }
        
    }

    closedir(dir);
}

/*
struct dirent {
    ino_t          d_ino;        inode 编号 
    off_t          d_off;        目录流偏移，内核内部用，作业基本不用 
    unsigned short d_reclen;     当前这个dirent结构体的长度 
    unsigned char  d_type;       文件类型（DT_DIR / DT_REG / DT_LNK …） 
    char           d_name[256];  文件名
};
*/