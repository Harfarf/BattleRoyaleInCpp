#pragma once
class IDrawable
{
    public:

        virtual std::string GetASCII() const
        {
            return R"(
                 O
                /|\
                / \
            )";
        }
        
        virtual void DrawAscii() = 0;

        virtual ~IDrawable() = default;
};

