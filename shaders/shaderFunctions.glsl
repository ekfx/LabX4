float attenuationCalc(Light light, float dist) {
  return 1.0 / (light.constant + light.linear * dist + light.quadratic * (dist * dist));
}

float flashlightCalc(Light light, vec3 lightDir) {
  float flashlight = dot(lightDir, -light.direction);
  return smoothstep(light.cutIn, light.cutOff, flashlight);
  // the minus x to cutOff is the greater cutOff,
  // as explained in learnopengl.com, fot is cossine,
  // so the greater degrees input, less the cossine value,
  // so the cossine minus something is a greater scope.
  // https://learnopengl.com/img/lighting/light_casters_cos.png

  // we have where the light is pointing to, and we have the
  // cossine value of the range of the dot product.
  // we get the dot product between the light pointing direction and the
  // light direction to fragment, then we get a cossine value and this
  // is the cossine value of the current fragment. made that we receive
  // from uniform or from the light struct, the max range, if the dot
  // product of our fragment is greater than the max range, this will not
  // be calculated.
  // Here we are creating a other cossin value as the minimum dot product,
  // So if the current cossine is greater than the maximum and less than
  // the minimum, it will be just 0.0 or 1.0(this means it will be inside the flashlight),
  // else it will do a soft curve between them.
  // Remember: cossine values start at 1.0 for 0° angles and go to 0.0 for
  // 180°. https://www.shader-learn.com/glsl/smoothstep
}

vec3 diffuseCalc(Light light, vec3 lightDir, vec3 normal) {
  return vec3((max(dot(lightDir, normal), 0.0))) * light.diffuse;
}

vec3 specularCalc(Light light, vec3 lightDir, vec3 viewDir, vec3 reflectDir, float shininess) {
  return vec3(pow(max(dot(reflectDir, viewDir), 0.0), shininess)) * light.specular;
}

//////////////////////////////////////////////////////////////////////////////////////////

vec3 lightning(Light light, LightingMap map, vec3 Normal, vec3 FragPos, vec3 ViewPos, vec3 TexCoord) {
  vec4 map_diffuse = texture(map.diffuse, vec2(TexCoord));
  vec4 map_specular = texture(map.specular, vec2(TexCoord));

  vec3 normal = normalize(Normal);
  vec3 lightDir, viewDir, reflectDir;
  vec3 diffuse;
  vec3 specular;
  vec3 ambient;
  float dist;
  float attenuation;
  float flashlight = 1.0;

  lightDir = normalize(light.position - FragPos);
  reflectDir = reflect(-lightDir, normal);
  viewDir = normalize(ViewPos - FragPos);

  if (light.direction != vec3(0.0)) {
    attenuation = attenuationCalc(light, distance(FragPos, light.position));
    flashlight = flashlightCalc(light, lightDir);
  } else {
    attenuation = 1.0;
  }

  // Lighting Functions
  ambient = light.ambient * vec3(map_diffuse);
  diffuse = diffuseCalc(light, lightDir, normal) * vec3(map_diffuse) * flashlight * attenuation;
  specular = specularCalc(light, lightDir, viewDir, reflectDir, map.shininess) * vec3(map_specular) * flashlight * attenuation;

  return vec3(ambient + diffuse + specular);
}
