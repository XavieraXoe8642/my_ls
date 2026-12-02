//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>
#include<sys/stat.h> 
#include<pwd.h>       
#include<grp.h>        
#include<time.h>      


void list_dir_long(const char *dirpath, int show_long);

void print_type_perm(mode_t mode);

int main(int argc , char *argv[])
{
    int show_long=0;  //作为开关，判断要不要打印文件的信息
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)  //该代码默认都会输入 -l
    {
        if(strcmp(argv[1],"-l")==0)
            show_long=1;  //打开开关，要打印文件的信息
        if(argc==3)
            target_dir = argv[2];  //转换目录
    }
    list_dir_long(target_dir, show_long);
    return 0;
}


void list_dir_long(const char *dirpath, int show_long)
{

    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct passwd *pw;
    //<pwd.h>中包含的结构体    
    struct group  *gr;
    //<grp.h>中包含的结构体  
    char time_buf[20];
    //
/*
getpwuid()、getgrgid() 的接口设计，返回的本身就是结构体指针
根据UID查询用户信息
struct passwd *getpwuid(uid_t uid);
根据GID查询组信息
struct group  *getgrgid(gid_t gid);

1. 绝对不能 free(pw)、free(gr)
这块内存不是malloc堆内存，是库的静态全局内存，free会直接段错误
2. 这个接口是非线程安全的
再次调用getpwuid，同一块静态缓冲区内容会被覆盖，上一次pw指向的数据会被改掉
*/
    struct dirent *entry;
    struct stat st;
    char fullpath[1024];

    while((entry=readdir(dir)) != NULL)
    {
        if(entry->d_name[0]=='.')  //默认不打印隐藏文件
        {
            continue;
        }
        else
        {
            snprintf(fullpath, sizeof(fullpath), "%s/%s", dirpath, entry->d_name);
            if(lstat(fullpath,&st)==-1)
            {
                perror("lstat");
                continue;
            }

            if(show_long)
            {
                // 权限
                print_type_perm(st.st_mode);
                // 硬链接数
                printf("%ld ", st.st_nlink);

                // 用户名
                pw = getpwuid(st.st_uid);
                if (pw != NULL)
                    printf("%s ", pw->pw_name);
                else
                    printf("%d ", st.st_uid);

                // 组名
                gr = getgrgid(st.st_gid);
                if (gr != NULL)
                    printf("%s ", gr->gr_name);
                else
                    printf("%d ", st.st_gid);

                // 文件大小
                printf("%6ld ", st.st_size);

                // 修改时间，格式化
                strftime(time_buf, sizeof(time_buf), "%b %d %H:%M", localtime(&st.st_mtime));
                printf("%s ", time_buf);

                // 文件名
                printf("%s\n",entry->d_name);
            }
            else
                printf("%s   ",entry->d_name);

        }
    }

    closedir(dir);
}


/*
 * 函数：print_perm
 * 功能：把 stat 的 mode 转为 ls 风格权限字符串，如 -rwxr-xr--
 */
void print_type_perm(mode_t mode)
{
    char type_perm[11] = "----------";  //初始化先默认都是 -

    // 文件类型
    if (S_ISREG(mode))  type_perm[0] = '-';
    if (S_ISDIR(mode))  type_perm[0] = 'd';
    if (S_ISLNK(mode))  type_perm[0] = 'l';
    if (S_ISCHR(mode))  type_perm[0] = 'c';
    if (S_ISBLK(mode))  type_perm[0] = 'b';
    if (S_ISFIFO(mode)) type_perm[0] = 'p';
    if (S_ISSOCK(mode)) type_perm[0] = 's';

    // 用户权限
    type_perm[1] = (mode & S_IRUSR) ? 'r' : '-';
    type_perm[2] = (mode & S_IWUSR) ? 'w' : '-';
    type_perm[3] = (mode & S_IXUSR) ? 'x' : '-';
    // 组权限
    type_perm[4] = (mode & S_IRGRP) ? 'r' : '-';
    type_perm[5] = (mode & S_IWGRP) ? 'w' : '-';
    type_perm[6] = (mode & S_IXGRP) ? 'x' : '-';
    // 其他用户权限
    type_perm[7] = (mode & S_IROTH) ? 'r' : '-';
    type_perm[8] = (mode & S_IWOTH) ? 'w' : '-';
    type_perm[9] = (mode & S_IXOTH) ? 'x' : '-';

    printf("%s ", type_perm);
}

/*
st_mode 配套宏（判断文件类型）
这些宏定义在 <sys/stat.h>，但是属于 POSIX扩展宏，不是C标准自带的宏。
S_ISREG(st_mode)   // 普通文件 -
S_ISDIR(st_mode)   // 目录 d
S_ISLNK(st_mode)   // 软链接 l（stat拿不到，要用lstat）
S_ISCHR(st_mode)   // 字符设备 c
S_ISBLK(st_mode)   // 块设备 b
S_ISFIFO(st_mode)  // 管道 p
S_ISSOCK(st_mode)  // socket s
*/


//问题：
//1.排版，要对齐
//2.排序，现在是非字典升序


//系统自带的结构体
/*
struct stat {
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