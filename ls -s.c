//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>
#include<sys/stat.h> 
#include<unistd.h> 

void list_dir_size(const char *dirpath, int show_size);

int main(int argc , char *argv[])
{
    int show_size=0;  //作为开关，判断要不要打印隐藏文件
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)
    {
        if(strcmp(argv[1],"-s")==0)
            show_size=1;  //打开开关，要打印隐藏文件
        if(argc==3)
            target_dir = argv[2];  //转换目录
    }

    list_dir_size(target_dir,show_size);
    return 0;
}

void list_dir_size(const char *dirpath, int show_size)
{
    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    struct stat st;
    char fullpath[1024];
    //在栈上开一个字符数组，缓冲区，用来存拼接好的完整路径字符串

    while((entry=readdir(dir)) != NULL)
    {
        snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
        if(stat(fullpath,&st)==-1)
        {
            perror("stat");
            continue;
        }

        if(entry->d_name[0]=='.')  //默认不打印隐藏文件
        {
            continue;
        }
        else
        {
            if(show_size)  //d_name文件名字符串
                printf("%lld ",(long long)st.st_blocks);
            printf("%s   ",entry->d_name);
        }
    }

    closedir(dir);
}


//系统自带的结构体
/*struct stat {
    dev_t     st_dev;     // 文件所在设备ID
    ino_t     st_ino;     // -i 要用：inode号
    mode_t    st_mode;    // -l 要用：文件类型 + 权限
    nlink_t   st_nlink;   // -l 要用：硬链接数
    uid_t     st_uid;     // -l 要用：所有者UID
    gid_t     st_gid;     // -l 要用：所属组GID
    dev_t     st_rdev;    // 特殊设备文件ID（ls一般不用）
    off_t     st_size;    // -l 要用：文件字节大小
    blksize_t st_blksize; // IO最优块大小（基本不用）
    blkcnt_t  st_blocks;  // -s 要用：占用512B块的数量，ls -s就是打印这个
    time_t    st_atime;   // 最后访问时间
    time_t    st_mtime;   // -t 要用：最后修改时间，用来排序
    time_t    st_ctime;   // 文件状态修改时间
};
*/

/*
struct dirent {
    ino_t          d_ino;          inode 编号    
    off_t          d_off;          目录流偏移，内核内部用，作业基本不用    
    unsigned short d_reclen;       当前这个dirent结构体的长度    
    unsigned char  d_type;         文件类型（DT_DIR / DT_REG / DT_LNK …）    
    char           d_name[256];    文件名
*/




/*
stat() 必须给它完整路径才能找到这个文件。
stat(路径, &st)：
根据完整路径 fullpath，去内核读取这个文件的元信息，填到结构体变量 st 里面。
• 成功返回 0
• 失败返回 -1


snprintf(fullpath, sizeof(fullpath), "%s/%s", dir_path, entry->d_name);
参数解释：
1. fullpath：输出缓冲区，结果写到这里
2. sizeof(fullpath)：缓冲区总大小，防止溢出（这是 snprintf 核心优势）
3. "%s/%s"：格式化模板，拼接两个字符串，中间加 /
4. dir_path：目录路径，比如 "."（当前目录）、"/home"
5. entry->d_name：单纯文件名，比如 "a.c"

*/