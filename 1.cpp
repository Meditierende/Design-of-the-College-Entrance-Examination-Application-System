// 2024.5.16

#include<string>
#include<iostream>
#include<cstdlib>
#include<list>

using namespace std;

//实现一个自己的输入输出流，改装相应的功能
class IO_Stream
{
	public:
	
	template<typename T>
	IO_Stream& operator<<(T obj)
	{
		cout<<obj;
		return *this;
	}
	
	template<typename T>
	IO_Stream& operator>>(T& obj)
	{
		cin>>obj;
		return *this;
	}
	
	inline void cls()
	{
		system("cls");
	}
	
	inline char get()
	{
		char c;
		while((c=cin.get())=='\n');
		cin.ignore(1024,'\n');
		return c;
	}
	
};

//特化	
template<>
IO_Stream& IO_Stream::operator>>(float& obj)
{
	while(true)
	{
		if(!(cin>>obj))
		{
			cout<<"输入不合法，请重新输入：";
			cin.clear();
			cin.ignore(1024,'\n');
			continue;
		}
		if(obj<0)
		{
			cout<<"数字不能小于0，请重新输入：";
			continue;
		}
		cin.ignore(1024,'\n');
		break;
	}
	return *this;
}
	
template<>
IO_Stream& IO_Stream::operator>>(int& obj)
{
	while(true)
	{
		if(!(cin>>obj))
		{
			cout<<"输入不合法，请重新输入：";
			cin.clear();
			cin.ignore(1024,'\n');
			continue;
		}
		if(obj<=0)
		{
			cout<<"数字不能小于或等于0，请重新输入：";
			continue;
		}
		cin.ignore(1024,'\n');
		break;
	}
	return *this;
}

template<>
IO_Stream& IO_Stream::operator>>(string& obj)
{
	if(!cin.peek()) cin.get();  //吃回车
	getline(cin,obj);
	return *this;
}

//换行
IO_Stream& ed(IO_Stream& u)
{
	cout<<endl;
	return u;
}

//暂停
IO_Stream& pause(IO_Stream& u)
{
	ed(u);
	system("pause");
	return u;
}


//用于 io<<ed，io<<pause
template<>
IO_Stream& IO_Stream::operator<<(IO_Stream &(*func)(IO_Stream &))
{
	return func(*this);
}

IO_Stream io;

//------------------------------------------

//考生类
class Student
{
	public:
	
	string name;               //名字
	string exam_number;        //考生号
	string graduate_school;    //毕业学校
	float total_score = 0;     //高考总分
	string address;            //住址
	string phone_number;       //电话号码
	
};

//专业类
class Major
{
	public:
	
	string recruit_code;        //招生代码
	string major_name;          //专业名
	string subject;             //所属学科
	string institution;         //所属院校
	int plan_population = 0;    //计划人数
	int recruit_num = 0;        //报名人数
};


//志愿填报
class College_Application
{
	public:
	
	Student* student;            //考生
	Major* majors = nullptr;     //专业数组
	int majors_num = 0;          //专业数量
	string major_adjustment;     //调剂说明
	string note;                 //备注
};

//------------------------------------------


//志愿填报系统
class CS_System
{
	private:
	enum type {ST,MJ,CA};
	
	list<Student> students;
	list<Major> majors;
	list<College_Application> applications;
	
	//添加信息
	bool append_info(type t)
	{
		if(t==ST)  //添加考生
		{
			Student stu;
			io << "请输入考生姓名：" >> stu.name
			   << "请输入考生考号：" >> stu.exam_number
			   << "请输入考生毕业学校：" >> stu.graduate_school
			   << "请输入考生高考总分：" >> stu.total_score
			   << "请输入考生住址：" >> stu.address
			   << "请输入考生电话号码：" >> stu.phone_number;
			
			students.push_back(stu);
			io << "录入成功！" << pause;
		}
		else if(t==MJ) //添加专业
		{
			Major mj;
			io << "请输入招生代码：" >> mj.recruit_code
			   << "请输入专业名：" >> mj.major_name
			   << "请输入专业所属学科：" >> mj.subject
			   << "请输入专业所属院校：" >> mj.institution
			   << "请输入计划招生人数：" >> mj.plan_population;
			
			majors.push_back(mj);
			io << "录入成功！" << pause;
		}
		else  //志愿填报
		{
			College_Application ca;
			string str;
			
			if(!query_info(ST,str)) return false;
			auto ST_it = students.begin();
			for(;ST_it!=students.end();ST_it=next(ST_it))
			{
				if((*ST_it).name==str) break;
			}
			ca.student = &(*ST_it);
			
			bool flag = true;
			while(flag)
			{
				if(majors.size()==0)
				{
					io<< "暂无专业可报名！"<< pause;
					return false;
				}
				
				
				if(query_info(MJ,str))
				{
					bool repeat_flag = false;   //判断是否重复报
					bool full_flag = false;     //判断是否已满人
					
					//先检查是否重复报名
					for(int u=0;u<ca.majors_num;u++)
					{
						if(ca.majors[u].major_name==str)
						{
							repeat_flag = true;
							break;
						}
					}
					
					//再检查是否满人
					for(const auto& x:majors)
					{
						if(x.recruit_num==x.plan_population)
						{
							full_flag = true;
							break;
						}
					}
					
					if(repeat_flag)
					{
						io << "已报名该志愿！填报取消！" <<ed;
					}
					else if(full_flag)
					{
						io << "该专业已满人！填报取消！" <<ed;
					}
					else
					{
						auto MJ_it = majors.begin();
					    for(; MJ_it!=majors.end(); MJ_it=next(MJ_it))
				    	{
				    		if(MJ_it->major_name==str) break;
				    	}
				    	
				    	MJ_it->recruit_num++;
					    ca.majors_num++;
				    	Major* new_majors = new Major[ca.majors_num];
					
					    for(int i=0;i<ca.majors_num-1;i++)
				    	{
					    	new_majors[i] = ca.majors[i];
				    	}
				    	new_majors[ca.majors_num-1] = *MJ_it;
					
				    	std::swap(new_majors,ca.majors);
				    	if(new_majors!=nullptr) delete[] new_majors;
				    	io << "填报成功！" <<ed;
					}
				}
				
				io << ed << "是否继续填报志愿？(Y-是|N-否)" <<ed
				   << "输入 字母+回车 以选择："<<ed;
				
				bool _flag = true;
				while(_flag)
				{
					switch(io.get())
					{
						case 'y':
						case 'Y': 
						_flag=false;
						break;
						
						case 'N':
						case 'n':
						_flag=false;
						flag=false;
						break;
						
						default: continue;
					}
				}
			}
			
			
			io << "请输入调剂说明：" >> ca.major_adjustment
			   << "请输入备注：" >> ca.note;
			
			applications.push_back(ca);
			io << "填报成功！" << pause;
		}
		return true;
	}
	
	//修改信息
	bool change_info(type t)
	{
		string name;
		if(t==ST)
		{
			if(show_info(t,false,&name))
			{
				auto it = students.begin();
				for(;it!=students.end();it=next(it))
				{
					if(name==(*it).name) break;
				}
				
				io<<ed
				  <<"是否确认修改？ (Y-是/N-否)"<<ed
				  <<"输入 字母+回车 以选择："<<ed;
				
				bool flag = true;
				while(flag)
				{
					switch(io.get())
					{
						case 'y':
						case 'Y':
						flag = false;
						break;
						
						case 'n':
						case 'N':
						return false;
						break;
					}
				}
				
				io << "请输入新的考生姓名：" >> (*it).name
			       << "请输入新的考生考号：" >> (*it).exam_number
			       << "请输入新的考生毕业学校：" >> (*it).graduate_school
			       << "请输入新的考生高考总分：" >> (*it).total_score
			       << "请输入新的考生住址：" >> (*it).address
			       << "请输入新的考生电话号码：" >> (*it).phone_number
			       << ed << "修改成功！" << pause;
			}
			else
			{
				io<<pause;
				return false;
			}
		}
		else if(t==MJ)
		{
			if(show_info(t,false,&name))
			{
				auto it = majors.begin();
				for(;it!=majors.end();it=next(it))
				{
					if(name==(*it).major_name) break;
				}
				
				io<<ed
				  <<"是否确认修改？ (Y-是/N-否)"<<ed
				  <<"输入 字母+回车 以选择："<<ed;
				
				bool flag = true;
				while(flag)
				{
					switch(io.get())
					{
						case 'y':
						case 'Y':
						flag = false;
						break;
						
						case 'n':
						case 'N':
						return false;
						break;
					}
				}
				
				io << "请输入新的专业代码：" >> (*it).recruit_code
				   << "请输入新的专业名：" >> (*it).major_name
				   << "请输入新的所属学科：">> (*it).subject
			       << "请输入新的所属院校：" >> (*it).institution
			       << "请输入新的计划人数：" >> (*it).plan_population
			       << ed << "修改成功！" << pause;
			}
			else
			{
				io<<pause;
				return false;
			}
		}
		
		return true;
	}
	
	//浏览信息
	bool show_info(type t,bool allshow,string* name=nullptr)
	{
		bool pause_flag = true;
		if(allshow)
		{
			if(t==ST)
			{
				if(students.size()==0)
				{
					io << "当前没有任何考生信息！" << ed << pause;
					return false;
				}
				
				for(const auto& x:students)
				{
					io<<ed
					  <<"学生名："<<x.name<<ed
					  <<"学生考号："<<x.exam_number<<ed
					  <<"考生毕业学校："<<x.graduate_school<<ed
					  <<"考生高考总分："<<x.total_score<<ed
					  <<"考生住址："<<x.address<<ed
					  <<"考生电话号码："<<x.phone_number<<ed;
				}
			}
			else if(t==MJ)
			{
				if(majors.size()==0)
				{
					io << "当前没有任何专业信息！" << ed << pause;
					return false;
				}
				
				for(const auto& x:majors)
				{
					io<<ed
					  <<"招生代码："<<x.recruit_code<<ed
					  <<"专业名："<<x.major_name<<ed
					  <<"所属学科："<<x.subject<<ed
					  <<"所属院校："<<x.institution<<ed
					  <<"计划人数："<<x.plan_population<<ed;
				}
			}
			else
			{
				if(applications.size()==0)
				{
					io << "暂无志愿投递！" << ed << pause;
					return false;
				}
				
				auto it = applications.begin();
				bool flag = true;
				while(flag)
				{
					io.cls();
					io << "******************************" << ed
					   << "1-返回上一页" <<ed
					   << "2-查看下一页" <<ed
					   << "0-退出\n" <<ed
					   << "******************************" << ed
					   << "学生名："<< it->student->name << ed
					   << "学生高考考号："<< it->student->exam_number <<ed
					   << "学生毕业学校："<< it->student->graduate_school <<ed
					   << "学生高考总分："<< it->student->total_score <<ed
					   << "学生住址："<< it->student->address <<ed
					   << "学生电话号码："<< it->student->phone_number <<ed
					   << ed;
					   
					   for(int i=0;i< it->majors_num;i++)
					   {
					   	io << "第"<< i+1 <<"志愿："<< ed
					   	   << "招生代码：" << it->majors[i].recruit_code <<ed
					   	   << "专业名：" << it->majors[i].major_name <<ed
					   	   << "所属学科：" << it->majors[i].subject <<ed
					   	   << "所属院校：" << it->majors[i].institution <<ed
					   	   << "计划人数：" << it->majors[i].plan_population <<ed
					   	   << ed;
					   }
					   
					io << "******************************" << ed
					   << ed
					   << "志愿调剂说明：" << it->major_adjustment << ed
					   << "备注：" << it->note << ed
					   << ed
					   << "******************************" << ed;
					
					
					switch(io.get())  //实现翻页浏览功能
					{
						case '0':  //退出浏览
						pause_flag = false;
						flag = false;
						break;
						
						case '1':  //下一页
						//先更新再检测迭代器，如果it是尾指针，就指回首指针
						it = next(it);
						if(it==applications.end()) it=applications.begin();
						break;
						
						case '2':  //上一页
						//先检测再更新迭代器，如果it是首指针，就指回尾指针
						if(it==applications.begin()) it=applications.end();
						it = prev(it);
						break;
					}
				}
			}
		}
		else
		{
			if(name==nullptr) name = new string;
			if(query_info(t,*name))
			{
				if(t==ST)
				{
					for(const auto& x:students)
					{
						if(x.name==*name)
						{
							io<<ed
						  	<<"学生名："<<x.name<<ed
						 	 <<"学生考号："<<x.exam_number<<ed
						 	 <<"考生毕业学校："<<x.graduate_school<<ed
						 	 <<"考生高考总分："<<x.total_score<<ed
						 	 <<"考生住址："<<x.address<<ed
						 	 <<"考生电话号码："<<x.phone_number<<ed;
						    break;
						}
					}
				}
				else if(t==MJ)
				{
					for(const auto& x:majors)
					{
						if(x.major_name==*name)
						{
							io<<ed
						  	<<"招生代码："<<x.recruit_code<<ed
						 	 <<"专业名："<<x.major_name<<ed
						 	 <<"所属学科："<<x.subject<<ed
						 	 <<"所属院校："<<x.institution<<ed
						 	 <<"计划人数："<<x.plan_population<<ed;
						    break;
						}
					}
				}
				else
				{
					auto it = applications.begin();
					for(;it!=applications.end();it=next(it))
					{
						if(it->student->name==*name)
						{
							io.cls();
							io << "******************************" << ed
							<< "学生名："<< it->student->name << ed
							<< "学生高考考号："<< it->student->exam_number <<ed
							<< "学生毕业学校："<< it->student->graduate_school <<ed
							<< "学生高考总分："<< it->student->total_score <<ed
							<< "学生住址："<< it->student->address <<ed
							<< "学生电话号码："<< it->student->phone_number <<ed
							<< ed;
							
							for(int i=0;i< it->majors_num;i++)
							{
								io << "第"<< i+1 <<"志愿："<< ed
								<< "招生代码：" << it->majors[i].recruit_code <<ed
								<< "专业名：" << it->majors[i].major_name <<ed
								<< "所属学科：" << it->majors[i].subject <<ed
								<< "所属院校：" << it->majors[i].institution <<ed
								<< "计划人数：" << it->majors[i].plan_population <<ed
								<< ed;
							}
							
							io << "******************************" << ed
							<< ed
							<< "志愿调剂说明：" << it->major_adjustment << ed
							<< "备注：" << it->note << ed
							<< ed
							<< "******************************" << ed;
							break;
						}
					}
				}
				pause_flag = false;
			}
			else return false;
		}
		if(pause_flag) io<<pause;
		return true;
	}
	
	//删除信息
	bool delete_info(type t)
	{
		string name;
		if(t==ST)
		{
			if(show_info(t,false,&name))
			{
				auto it = students.begin();
				for(;it!=students.end();it=next(it))
				{
					if(name==(*it).name) break;
				}
				
				io<<ed
				  <<"是否确认删除？ (Y-是/N-否)"<<ed
				  <<"输入 字母+回车 以选择："<<ed;
				
				bool flag = true;
				while(flag)
				{
					switch(io.get())
					{
						case 'y':
						case 'Y':
						flag = false;
						break;
						
						case 'n':
						case 'N':
						return false;
						break;
					}
				}
				
				students.erase(it);
				io << ed << "删除成功！" << pause;
			}
			else
			{
				io<<pause;
				return false;
			}
		}
		else if(t==MJ)
		{
			if(show_info(t,false,&name))
			{
				auto it = majors.begin();
				for(;it!=majors.end();it=next(it))
				{
					if(name==(*it).major_name) break;
				}
				
				io<<ed
				  <<"是否确认删除？ (Y-是/N-否)"<<ed
				  <<"输入 字母+回车 以选择："<<ed;
				
				bool flag = true;
				while(flag)
				{
					switch(io.get())
					{
						case 'y':
						case 'Y':
						flag = false;
						break;
						
						case 'n':
						case 'N':
						return false;
						break;
					}
				}
				
				majors.erase(it);
				io << ed << "删除成功！" << pause;
			}
			else
			{
				io<<pause;
				return false;
			}
		}
		
		return true;
	}
	
	
	//查询信息
	bool query_info(type t,string& name)
	{
		if(t==ST)
		{
			if(students.size()==0)
			{
				io << "当前没有任何考生信息！" << ed;
				return false;
			}
			io << "请输入目标考生名：" >> name;
			
			for(const auto& x:students)
			{
				if(x.name==name)
				{
					io << "已找到目标考生！" << ed;
					return true;
				}
			}
			io << "未找到目标考生！"<< ed;
			return false;
		}
		else if(t==MJ)
		{
			if(majors.size()==0)
			{
				io << "当前没有任何专业信息！" << ed;
				return false;
			}
			io << "请输入目标专业名：" >> name;
			
			for(const auto& x:majors)
			{
				if(x.major_name==name)
				{
					io << "已找到目标专业！" << ed;
					return true;
				}
			}
			io << "未找到目标专业！"<< ed;
			return false;
		}
		else
		{
			if(applications.size()==0)
			{
				io << "暂无志愿投递！" << ed;
				return false;
			}
			io << "请输入目标考生名：" >> name;
			
			for(const auto& x:applications)
			{
				if(x.student->name == name)
				{
					io << "已找到目标志愿！" << ed;
					return true;
				}
			}
			io << "未找到目标志愿！"<< ed;
			return false;
		}
	}
	
	
//------------------------------------------
	
	
	public:
	
	//主菜单
	char main_menu()
	{
		io.cls();
		io << "*****************************" <<ed
		   << "* 欢迎登录高考志愿填报系统! *" <<ed
		   << "*****************************" <<ed
		   << "* 1.考生信息系统            *" <<ed
		   << "* 2.专业信息系统            *" <<ed
		   << "* 3.志愿填报系统            *" <<ed
		   << "* 0.退出                    *" <<ed
		   << "*****************************" <<ed
		   << "请输入：(输入数字，然后回车)" <<ed;
		   return io.get();
	}
	
		
	void student_menu()
	{
		io.cls();
	    io << "*****************************" <<ed
    	   << "*       考生信息系统        *" <<ed
	       << "*****************************" <<ed
    	   << "* 1.添加考生信息            *" <<ed
	       << "* 2.修改考生信息            *" <<ed
    	   << "* 3.浏览所有考生信息        *" <<ed
    	   << "* 4.删除考生信息            *" <<ed
    	   << "* 5.查询考生信息            *" <<ed
	       << "* 0.返回上一菜单            *" <<ed
    	   << "*****************************" <<ed
	       << "请输入：(输入数字，然后回车)" <<ed;
	}
	
	void major_menu()
	{
		io.cls();
	    io << "*****************************" <<ed
    	   << "*       专业信息系统        *" <<ed
	       << "*****************************" <<ed
    	   << "* 1.添加专业信息            *" <<ed
	       << "* 2.修改专业信息            *" <<ed
    	   << "* 3.浏览所有专业信息        *" <<ed
    	   << "* 4.删除专业信息            *" <<ed
    	   << "* 5.查询专业信息            *" <<ed
	       << "* 0.返回上一菜单            *" <<ed
    	   << "*****************************" <<ed
	       << "请输入：(输入数字，然后回车)" <<ed;
	}
	
	void apply_menu()
	{
		io.cls();
	    io << "*****************************" <<ed
    	   << "*       志愿填报系统        *" <<ed
	       << "*****************************" <<ed
    	   << "* 1.投递志愿填报            *" <<ed
    	   << "* 2.修改志愿填报            *" <<ed
	       << "* 3.浏览所有志愿填报        *" <<ed
	       << "* 4.删除志愿填报            *" <<ed
	       << "* 5.查询志愿填报            *" <<ed
	       << "* 0.返回上一菜单            *" <<ed
    	   << "*****************************" <<ed
	       << "请输入：(输入数字，然后回车)" <<ed;
	}
	
	//模块选择
	void module(type t)
	{
		while(true)
		{
			switch(t)
			{
				case ST: student_menu(); break;
				case MJ: major_menu(); break;
				case CA: apply_menu(); break;
			}
			
			switch(io.get())
			{
				case '1':
				append_info(t);
				break;
				
				case '2':
				change_info(t);
				break;
				
				case '3':
				show_info(t,true);
				break;
				
				case '4':
				delete_info(t);
				break;
				
				case '5':
				show_info(t,false);
				io<<pause;
				break;
				
				case '0':
				return;
			}
		}
	}
	
	//运行
	void run()
	{
		while(true)
		{
			switch(main_menu())
			{
				case '1':
				module(ST);
				break;
				
				case '2':
				module(MJ);
				break;
				
				case '3':
				module(CA);
				break;
				
				case '0':
				io << ed << "欢迎下次使用！" << pause;
				return;
			}
			
		}
	}
	
	
	
};


//------------------------------------------


int main()
{
	CS_System sys;
	sys.run();
}