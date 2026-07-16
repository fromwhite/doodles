// #include "attributes.h"

// void Attributes::Add(
//     Attribute attribute
// )
// {
//     mAttributes.push_back(
//         attribute
//     );
// }

// void Attributes::Bind(
//     wgpu::RenderPassEncoder& pass
// )
// {

//     for(
//         uint32_t i = 0;
//         i < mAttributes.size();
//         i++
//     )
//     {

//         mAttributes[i].Bind(
//             pass,
//             i
//         );

//     }

// }

// std::vector<Attribute>& Attributes::Get()
// {
//     return mAttributes;
// }

#include "attributes.h"

void Attributes::Add(Attribute attribute) { mAttributes.push_back(attribute); }

void Attributes::Bind(wgpu::RenderPassEncoder &pass) {
  if (mAttributes.empty())
    return;

  mAttributes[0].Bind(pass, 0);
}

std::vector<Attribute> &Attributes::Get() { return mAttributes; }
