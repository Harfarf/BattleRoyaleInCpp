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
        
        /// @brief Renders the object to the output device (console/UI).
        virtual void DrawAscii() = 0;

        virtual ~IDrawable() = default;
};

