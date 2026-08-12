#include<iostream>
using namespace std;
class STRING
{
	char *s;
	public:
	// Default constructor
	STRING()
	{
		s=new char[1];
		s[0]='\0';
	}
	// Parameterized constructor
	STRING(const char *p)
	{
		int l;
		for(l=0;p[l];l++);
		s=new char[l+1];
		for(int i=0;i<=l;i++)
			s[i]=p[i];
	}
	// Copy constructor
	STRING(STRING &t)
	{
		int l;
		for(l=0;t.s[l];l++);
		s=new char[l+1];
		for(int i=0;i<=l;i++)
			s[i]=t.s[i];
	}
	// Assignment operator
	STRING operator=(STRING t)
	{
		int l;
		for(l=0;t.s[l];l++);
		delete []s;
		s=new char[l+1];
		for(int i=0;i<=l;i++)
			s[i]=t.s[i];
		return *this;
	}
	// + operator
	STRING operator+(STRING t)
	{
		STRING temp;
		int l1,l2;
		for(l1=0;s[l1];l1++);
		for(l2=0;t.s[l2];l2++);
		delete []temp.s;
		temp.s=new char[l1+l2+1];
		int i;
		for(i=0;s[i];i++)
			temp.s[i]=s[i];
		for(int j=0;t.s[j];j++,i++)
			temp.s[i]=t.s[j];
		temp.s[i]='\0';
		return temp;
	}
	// [] operator
	char operator[](int i)
	{
		return s[i];
	}
	~STRING()
	{
		delete []s;
		s=NULL;
	}
	friend ostream& operator<<(ostream&,STRING&);
	friend istream& operator>>(istream&,STRING&);
	friend int strlen(STRING);
	friend int strcmp(STRING,STRING);
	friend int strncmp(STRING,STRING,int);
	friend STRING strcpy(STRING,STRING);
	friend STRING strncpy(STRING,STRING,int);
	friend STRING strcat(STRING,STRING);
	friend STRING strncat(STRING,STRING,int);
	friend STRING strrev(STRING);
	friend STRING strupr(STRING);
	friend STRING strlwr(STRING);
	friend char* strchr(STRING,char);
	friend char* strrchr(STRING,char);
	friend char* strstr(STRING,STRING);
};
ostream& operator<<(ostream &out,STRING &t)
{
        out<<t.s;

        return out;
}

istream& operator>>(istream &in,STRING &t)
{
        in>>t.s;

        return in;
}
int strlen(STRING t)
{
	int l;
	for(l=0;t.s[l];l++);
	return l;
}
int strcmp(STRING s1,STRING s2)
{
	int i;
	for(i=0;s1.s[i] && s1.s[i]==s2.s[i];i++);
	return s1.s[i]-s2.s[i];
}
int strncmp(STRING s1,STRING s2,int n)
{
	int i;
	for(i=0;i<n && s1.s[i] && s1.s[i]==s2.s[i];i++);
	if(i==n)
		return 0;
	return s1.s[i]-s2.s[i];
}
STRING strcpy(STRING s1,STRING s2)
{
	int l;
	for(l=0;s2.s[l];l++);
	delete []s1.s;
	s1.s=new char[l+1];
	for(int i=0;i<=l;i++)
		s1.s[i]=s2.s[i];
	return s1;
}
STRING strncpy(STRING s1,STRING s2,int n)
{
	delete []s1.s;
	s1.s=new char[n+1];
	int i;
	for(i=0;i<n && s2.s[i];i++)
		s1.s[i]=s2.s[i];
	s1.s[i]='\0';
	return s1;
}
STRING strcat(STRING s1,STRING s2)
{
	int l1,l2;
	for(l1=0;s1.s[l1];l1++);
	for(l2=0;s2.s[l2];l2++);
	char *p=new char[l1+l2+1];
	int i;
	for(i=0;s1.s[i];i++)
		p[i]=s1.s[i];
	for(int j=0;s2.s[j];j++,i++)
		p[i]=s2.s[j];
	p[i]='\0';
	delete []s1.s;
	s1.s=p;
	return s1;
}
STRING strncat(STRING s1,STRING s2,int n)
{
	int l1,l2;
	for(l1=0;s1.s[l1];l1++);
	for(l2=0;s2.s[l2];l2++);
	if(l2>n)
		l2=n;
	char *p=new char[l1+l2+1];
	int i;
	for(i=0;s1.s[i];i++)
		p[i]=s1.s[i];
	for(int j=0;j<l2;j++,i++)
		p[i]=s2.s[j];
	p[i]='\0';
	delete []s1.s;
	s1.s=p;
	return s1;
}
STRING strrev(STRING s1)
{
	int l;
	char temp;
	for(l=0;s1.s[l];l++);
	int i=0;
	int j=l-1;
	while(i<j)
	{
		temp=s1.s[i];
		s1.s[i]=s1.s[j];
		s1.s[j]=temp;
		i++;
		j--;
	}
	return s1;
}
STRING strupr(STRING s1)
{
	for(int i=0;s1.s[i];i++)
	{
		if(s1.s[i]>='a' && s1.s[i]<='z')
			s1.s[i]=s1.s[i]-32;
	}
	return s1;
}
STRING strlwr(STRING s1)
{
	for(int i=0;s1.s[i];i++)
	{
		if(s1.s[i]>='A' && s1.s[i]<='Z')
			s1.s[i]=s1.s[i]+32;
	}
	return s1;
}
char* strchr(STRING s1,char ch)
{
	for(int i=0;s1.s[i];i++)
	{
		if(s1.s[i]==ch)
			return &s1.s[i];
	}

	return NULL;
}
char* strstr(STRING s1,STRING s2)
{
	int i,j;
	for(i=0;s1.s[i];i++)
	{
		for(j=0;s2.s[j];j++)
		{
			if(s1.s[i+j]!=s2.s[j])
				break;
		}
		if(s2.s[j]=='\0')
			return &s1.s[i];
	}
	return NULL;
}
int main()
{
	STRING s1("vector");
	STRING s2("stack");
	STRING s3;
	cout<<"s1 = "<<s1<<endl;
	cout<<"s2 = "<<s2<<endl;
	s3=s1+s2;
	cout<<"s3 = "<<s3<<endl;
	cout<<"Length of s1 = "<<strlen(s1)<<endl;
	s3=strrev(s1);
	cout<<"Reverse = "<<s3<<endl;
	s3=strupr(s1);
	cout<<"Upper = "<<s3<<endl;
	s3=strlwr(s1);
	cout<<"Lower = "<<s3<<endl;
	return 0;
}
