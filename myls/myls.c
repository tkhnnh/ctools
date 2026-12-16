#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <errno.h>
#include <pwd.h>
#include <sys/types.h>
#include <grp.h>
#include <time.h>




static void get_permissions(mode_t mode) 
{
	const mode_t masks[9] = { S_IRUSR, S_IWUSR, S_IXUSR,
				  S_IRGRP, S_IWGRP, S_IXGRP,
				  S_IROTH, S_IWOTH, S_IXOTH };
	const char letters[] = "rwxrwxrwx";

	putchar(S_ISDIR(mode) ? 'd' : '-');
	for (int i = 0; i < 9; i++) 
	{
		putchar((mode & masks[i]) ? letters[i] : '-');
	}
	putchar(' ');
}

static void get_owner(uid_t uid)
{
	struct passwd *pwd;
	pwd = getpwuid(uid);
	if (pwd == NULL)
	{
		printf("%u ", (unsigned) uid);
	} else {
		printf("%s", pwd->pw_name);
	}
	putchar(' ');
}

static void get_group(gid_t gid)
{
	struct group *group_info;
	if ((group_info = getgrgid(gid)) == NULL) 
	{
		printf("%u ", (unsigned) gid);
	} else
	{
		printf("%s", group_info->gr_name);
	}
	putchar(' ');
}


static int get_path(char *path, size_t size,const char *dir, struct dirent *de)
{
	
	int len = snprintf(path, size, "%s/%s", dir, de->d_name);
	if ((len < 0) |  ((size_t) len  >= size))
	{
		fprintf(stderr, "myls: path too long: %s/%s\n", dir, de->d_name);
		return -1;
	}
	return 0;
}

static void get_link_count(nlink_t nlink)
{
	printf("%lld", (long long) nlink);
	putchar(' ');
}

static void get_last_modify(time_t mtime)
{
	char out[32];
	struct tm *tm = localtime(&mtime);

	if (tm == NULL) { printf("%12s ", "?"); return; }

	strftime(out, sizeof out, "%b %e %H:%M", tm);
	printf("%s ", out);
}

static int recon(const char *path)
{
	struct stat buf;
	if (stat(path, &buf)  == -1) 
	{
		fprintf(stderr, "myls: %s: %s\n", path, strerror(errno));
		return -1;
	}
	get_permissions(buf.st_mode);
	get_link_count(buf.st_nlink);
	get_owner(buf.st_uid);
	get_group(buf.st_gid);
	printf("%lld  ", (long long)buf.st_size); // Size in bytes
	get_last_modify(buf.st_mtime); // Last time the content changed
	return 0;

}



static int get_total(DIR *dr, const char *dir) 
{
	long long blocks = 0;
	struct stat buf;
	struct dirent *de;
	char path[4096];

	while (( de = readdir(dr)) != NULL)
	{
		if (de->d_name[0] != '.') 
		{
			if (get_path(path, sizeof path, dir, de) == -1) continue;
			if (stat(path, &buf) == -1) 
			{
				fprintf(stderr, "myls: %s: %s\n", path, strerror(errno));
				return -1;
			}
			blocks += buf.st_blocks;
		}			
	}
	printf("total %lld\n", blocks /2);
	return 0;
}




static int list(const char *dir) 
{
	DIR *dr = opendir(dir);
	struct dirent *de;
	int rc_status = 0;
	char path[4096];

	if (dr == NULL) return -1;

	get_total(dr, dir);
	rewinddir(dr);
	while ((de = readdir(dr)) != NULL) 
	{
		if (de->d_name[0] != '.') 
		{
			if (get_path(path, sizeof path,dir,de) == -1) continue;
			if (recon(path) == -1) 
			{	
				rc_status = -1;
				continue;
			}
			printf("%s\n", de->d_name);
		}
	}
	closedir(dr);
	return rc_status;
}



int main(int argc, char* argv[]) 
{
	int status = 0;
	if (argc == 1)
	{
		if(list(".") == -1)
		{
			fprintf(stderr,"myls: %s\n", strerror(errno));
			status = 1;
		}
		return status;
	}

	for(int i = 1; i < argc; i++) {
		if (list(argv[i]) == -1) 
		{
			fprintf(stderr, "myls: cannot access '%s': %s\n", argv[i],strerror(errno));
			status = 1;
		}
	}

	return status;
}

