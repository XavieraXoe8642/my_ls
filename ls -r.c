//完成

#include<stdio.h>
#include<stdlib.h>
#include<dirent.h>
#include<string.h>
#include<sys/stat.h>

// 存放目录项名称的结构体
typedef struct 
{
    char name[256];
} DirEntry;

static int cmp_filename(const void *a,const void *b);  //static：这个函数只在当前源文件可见，外部不能调用，封装好习惯
void list_dir_reverse(const char *dirpath, int show_reverse);

int main(int argc , char *argv[])
{
    int show_reverse=0;  
    const char *target_dir = ".";  //定义一个指针，指向路径，先默认当前目录
    if(argc >= 2)
    {
        if(strcmp(argv[1],"-r")==0)
            show_reverse=1;  //打开开关，要反序打印
        {
            if(argc==3)
                target_dir = argv[2];  //转换目录
        }
    }
    else
        target_dir = argv[1];  //如果第一个参数不是-r

    list_dir_reverse(target_dir,show_reverse);
    return 0;
}


static int cmp_filename(const void *a,const void *b)
{
    const DirEntry *s1=(const DirEntry *)a;
    const DirEntry *s2=(const DirEntry *)b;
    return strcmp(s1->name,s2->name);
}
//比较函数，qsort专用，qsort规定：回调函数参数必须是const void*，void*万能指针，不知道是什么类型
/*按文件名字典序比较，这一步实现升序排序
    • 返回负数：s1排在s2前面
    • 返回正数：s2排在s1前面
    • 返回0：相等
*/

void list_dir_reverse(const char *dirpath, int show_reverse)
{
    DIR *dir = opendir(dirpath);  
    if(dir == NULL)
    {
        perror("opendir");
        return;
    }

    struct dirent *entry;  //结构体指针，访问成员时用-> 。
    DirEntry files[1024];  //结构体数组？结构体变量，访问成员时用. 。
    int count=0;  //记录读到多少个文件

    while((entry=readdir(dir)) != NULL)
    {
        if(entry->d_name[0]=='.')  //默认不打印隐藏文件
        {
            continue;
        }
        strcpy(files[count].name,entry->d_name);
        count++;
    }

    closedir(dir);

    qsort(files,count,sizeof(DirEntry),cmp_filename);
    /*qsort参数：
    1. 要排序数组首地址
    2. 有效元素个数count
    3. 单个元素大小
    4. 比较函数，告诉 qsort 怎么判断两个元素谁大谁小
    */

    if(show_reverse==0)
    {
        for(int i=0;i<count;i++)
        {
            printf("%s   ",files[i].name);
        }
    }
    else
    {
        for(int i=count-1;i>=0;i--)
        {
            printf("%s   ",files[i].name);
        }
    }
}


/*qsort函数原型：
void qsort(void *base, size_t nitems, size_t size, int (*compar)(const void *, const void*));
参数逐个说明：
    1. void *base
        待排序数组的首地址，万能指针，可以接收任意类型数组。
    2. size_t nitems
        数组里有效元素的个数，size_t 是无符号整数类型（unsigned）。
    3. size_t size
        数组单个元素占用字节大小，一般用 sizeof(类型) 来写，比如 sizeof(DirEntry)、sizeof(char *)。
    4. int (*compar)(const void *, const void *)
        比较函数指针。
*/