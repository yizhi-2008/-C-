#include <iostream>
#include <format>
#include <exception>
#include <string>
#include <source_location>
#include <chrono>


string gettime(){
    auto now=chrono::system_clock::now();
    string a=format("{%Y-%m-%d %H:%M:%S}",chrono::zoned_time{chrono::current_zene(),chrono::floor<chrono::seconds>(now)});
    return a;
}


class Myexception:public exception{
    private:
    string ful_str;
    public:
    Myexception(string message, auto loc=source_location:: current()):ful_str("["+gettime()+"] "+loc.file_name()+": "+to_string(loc.line()+" "+string(loc.function_name())+" "+message){}

    const char* what()const noexcept{
        cout<<ful.str;
    }
};


void foo(){
    throw Myexception(string("龚铭浩是大聪明"));
}

int main(){
    try{
        foo();
    }catch(const Myexception& e){
        e.what();
    }
}