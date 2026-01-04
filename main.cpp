#include <format>
#include <string_view>
#include <string>
#include <cstdio>

struct Frac
{
	long n;
	long d;
};

template<typename... Args>
void print(std::string_view fmt_str, Args&&... args)
{
	// make_format_args函数，接受参数包并返回一个对象，该对象包含适合格式化的已擦除类型的值。
	auto fmt_args{ std::make_format_args(args...) };
	// 然后将对象传递给vformat函数，vformat再返回适合打印的字符串
	std::string outstr{ std::vformat(fmt_str, fmt_args) };
	// fputs()比std::cout 高效得多。
	fputs(outstr.c_str(), stdout);
}

template<>
struct std::formatter<Frac>
{
	template<typename ParseContext>
	constexpr auto parse(ParseContext& ctx)
	{
		return ctx.begin();
	}

	template<typename FormatContext>
	auto format(const Frac& f, FormatContext& ctx) const
	{
		return format_to(ctx.out(), "{}/{}", f.n, f.d);
	}
};

int main()
{
	//float pi = 3.14f;
	//print("Π: {}", pi);

	Frac f{ 5, 3 };
	print("Frac: {}\n", f);
}
