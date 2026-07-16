#pragma once

#include "attribute.h"
#include <vector>

class Attributes {

public:
  void Add(Attribute attribute) { mAttributes.push_back(attribute); }

  void Bind(wgpu::RenderPassEncoder &pass) {

    for (uint32_t i = 0; i < mAttributes.size(); i++) {
      mAttributes[i].Bind(pass, i);
    }
  }

  std::vector<Attribute> &Get() { return mAttributes; }

private:
  std::vector<Attribute> mAttributes;
};
