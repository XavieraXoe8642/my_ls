//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>

void list_dir_all(const char *dirpath, int show_all);

int main(int argc , char *argv[])
{
    int show_all=0;  //作为开关，判断要不要打印隐藏文件
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)
    {
        if(strcmp(argv[1],"-a")==0)
            show_all=1;  //打开开关，要打印隐藏文件
        if(argc==3)
            target_dir = argv[2];  //转换目录
    }

    list_dir_all(target_dir,show_all);
    return 0;
}

void list_dir_all(const char *dirpath, int show_all)
{
    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct dirent *entry;
    //<dirent.h>中定义的结构体，用来存一条目录的条目信息
    //指针用来接收readdir()返回的地址
    while((entry=readdir(dir)) != NULL)
    {
        if(!show_all && entry->d_name[0]=='.')  //d_name文件名字符串
        {
            continue;
        }
        printf("%s   ",entry->d_name);
    }

    closedir(dir);
}

/*
1. DIR
是一个结构体类型（在 <dirent.h> 里定义，内部封装目录的状态），专门用来表示目录流。
我们一般不直接访问它里面的成员，只拿它的指针使用。

2. opendir(dirpath)
◦ 参数 dirpath：字符串，目录路径，比如 "."、"/home"
◦ 返回值：
◦ 成功：返回 DIR* 类型指针，我们存到变量 dir，后面传给 readdir()、closedir()
◦ 失败：返回 NULL（目录不存在、权限不够、不是目录都会失败）

3. DIR *dir = ...
定义一个目录流指针 dir，接收 opendir 的返回值。
*/

/*
readdir(dir)：
• 参数：之前 opendir 拿到的目录流指针 dir
• 作用：从目录流里读下一个文件条目
• 返回值：
    ◦ 读到条目：返回指向 struct dirent 的指针
    ◦ 读完所有文件 / 出错：返回 NULL
*/