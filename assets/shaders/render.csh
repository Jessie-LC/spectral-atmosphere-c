/*
MIT License

Copyright (c) 2026 Jessie-LC

Permission is hereby granted, free of charge, to any person obtaining a copy
of this software and associated documentation files (the "Software"), to deal
in the Software without restriction, including without limitation the rights
to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
copies of the Software, and to permit persons to whom the Software is
furnished to do so, subject to the following conditions:

The above copyright notice and this permission notice shall be included in all
copies or substantial portions of the Software.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
SOFTWARE.
*/

#version 460 core
#extension GL_ARB_shading_language_include : enable

layout (local_size_x = 32, local_size_y = 32, local_size_z = 1) in;

uniform sampler2D CIETexture;

uniform ivec2 RenderResolution;

layout(binding = 0, std430) buffer RenderBuffer {
    vec4 image[];
} rb;

layout(binding = 1, std430) buffer FramesBuffer {
    uint frames[];
} fb;

#define square(x) (x*x)
#define cube(x) (x*x*x)
#define pow4(x) (x*x*x*x)
#define pow5(x) (x*x*x*x*x)

const float  PI = 3.1415926;
const float TAU = PI * 2.0;

const float TURBIDITY = 1.1;

const uint NUMBER_OF_LAYERS = 3;

const uint T_STEP_COUNT = 8;
const uint S_STEP_COUNT = 16;

float NormalDistributionPDF(in float x, in float mean, in float standardDeviation) {
    return (1.0 / (standardDeviation * sqrt(2.0 * PI))) * exp(-0.5 * square((x - mean) / standardDeviation));
}

// 
// RNG
// 
// https://nullprogram.com/blog/2018/07/31/
uint lowbias32(uint x) {
    x ^= x >> 16;
    x *= 0x7feb352du;
    x ^= x >> 15;
    x *= 0x846ca68bu;
    x ^= x >> 16;
    return x;
}

uint randState;
void InitRand(uint seed) { randState = lowbias32(seed); }
uint RandNext() { return randState = lowbias32(randState); }
#define RandNext2() uvec2(RandNext(), RandNext())
#define RandNext3() uvec3(RandNext2(), RandNext())
#define RandNext4() uvec4(RandNext3(), RandNext())
#define RandNextF() (float(RandNext()) / float(0xffffffffu))
#define RandNext2F() (vec2(RandNext2()) / float(0xffffffffu))
#define RandNext3F() (vec3(RandNext3()) / float(0xffffffffu))
#define RandNext4F() (vec4(RandNext4()) / float(0xffffffffu))

vec3 GenerateUnitVector(vec2 hash) {
    hash.x *= TAU; hash.y = hash.y * 2.0 - 1.0;
    return vec3(vec2(sin(hash.x), cos(hash.x)) * sqrt(clamp(1.0 - hash.y * hash.y, 0.0, 1.0)), hash.y);
}

//
// PHASE
//
float HenyeyGreensteinPhase(float cosTheta, float g) {
    const float norm = 0.25/PI;

    float gg = g * g;
    return norm * ((1.0-gg) / pow(1.0+gg-2.0*g*cosTheta, 3.0/2.0));
}
float DrainePhase(in float u, in float g, in float a) {
    float p1 = (1.0 - pow(g, 2.0)) / pow(1.0 + pow(g, 2.0) - 2.0 * g * u, 3.0 / 2.0);
    float p2 = (1.0 + a * pow(u, 2.0)) / (1.0 + a * (1.0 + 2.0 * pow(g, 2.0)) / 3.0);
    return (1.0 / (4.0 * PI)) * p1 * p2;
}
float ApproximateMiePhase(in float cosTheta, in float d) {
    float g_hg;
    float g_d;
    float a;
    float wd;
    if(50.0 > d && d >= 5.0) {
        g_hg = exp(-0.990567 / (d - 1.67154));
        g_d  = exp(-2.20679 / (d + 3.91029)) - 0.428934;
        a    = exp(3.62489) - (8.29288 / (d + 5.52825));
        wd   = exp(-0.599085 / (d - 0.641583)) - 0.665888;
    } else if(d >= 1.5 && d < 5.0) {
        g_hg = 0.0604931 * log(log(d)) + 0.940256;
        g_d  = 0.500411 - (0.081287 / (-2.0 * log(d) + tan(log(d)) + 1.27551));
        a    = 7.30354 * log(d) + 6.31675;
        wd   = 0.026914 * (log(d) - cos(5.68947 * (log(log(d))- 0.0292149))) + 0.376475;
    } else if(d < 1.5 && d > 0.1) {
        float logD = log(d);
        float num = (logD - 0.238604) * (logD + 1.00667);
        float denom = 0.507522 - logD * 0.15677;
        float a = 1.19692 * cos(num / denom) + logD * 1.37932 + 0.0625835;

        g_hg = 0.862 - 0.143 * pow(log(d), 2.0);
        g_d  = 0.379685 * cos(a) + 0.344213;
        a    = 250.0;
        wd   = 0.146209 * cos(3.38707 * log(d) + 2.11193) + 0.316072 + 0.0778917 * log(d);
    } else if(d <= 0.1) {
        g_hg = 13.8 * pow(d, 2.0);
        g_d  = 1.1456 * d * sin(9.29044 * d);
        a    = 250.0;
        wd   = 0.252977 - 312.983 * pow(d, 4.3);
    }

    float henyeyGreenstein = (1.0 - wd) * HenyeyGreensteinPhase(cosTheta, g_hg);
    float draine = wd * DrainePhase(cosTheta, g_d, a);

    return henyeyGreenstein + draine;
}

// 
// ATMOSPHERE
// 
struct ray_t {
    vec3 position;
    vec3 direction;
};

struct sphere_t {
    vec3 position;
    float radius;
};

struct layer_t {
    float extinctionCoefficient; // kg/km^3
    float scatteringCoefficient; // kg/km^3
    float absorptionCoefficient; // kg/km^3
    float          scaleHeight0; // km
    float          scaleHeight1; // km
    float   maxDensityAltitude0; // km
    float   maxDensityAltitude1; // km
    float     densityTermScale0; // unitless
    float     densityTermScale1; // unitless
    float              diameter; // mu (micrometres)

    uint densityFunction; // The density function for this layer
    // 0 - exponential - rayleigh-like
    // 1 - thin layer exponential - fog-like
    // 2 - double exponential - multiple layers of the same gas rayleigh-like
    // 3 - thin layer double exponential - double layered fog-like
    // 4 - ozone-like
};

struct atmosphere_t {
    layer_t layers[NUMBER_OF_LAYERS];

    sphere_t inner;
    sphere_t outer;

    bool renderPlanet;
};

void InitializeAtmosphere(inout atmosphere_t atmosphere, vec3 position, float planetRadius, float atmosphereHeight, bool renderPlanet) {
    atmosphere.inner.position = position;
    atmosphere.inner.radius = planetRadius;
    atmosphere.outer.position = position;
    atmosphere.outer.radius = planetRadius + atmosphereHeight;

    atmosphere.renderPlanet = renderPlanet;

    // Rayleigh - Gas
    atmosphere.layers[0].scatteringCoefficient = 0.0;
    atmosphere.layers[0].absorptionCoefficient = 0.0;
    atmosphere.layers[0].extinctionCoefficient = 0.0;
    atmosphere.layers[0].scaleHeight0          = 8.0;
    atmosphere.layers[0].scaleHeight1          = 0.0;
    atmosphere.layers[0].maxDensityAltitude0   = 0.0;
    atmosphere.layers[0].maxDensityAltitude1   = 0.0;
    atmosphere.layers[0].densityTermScale0     = 0.0;
    atmosphere.layers[0].densityTermScale1     = 0.0;
    atmosphere.layers[0].diameter              = 1e-3;
    atmosphere.layers[0].densityFunction       = 0;

    // Mie - Aerosol
    atmosphere.layers[1].scatteringCoefficient = 0.0;
    atmosphere.layers[1].absorptionCoefficient = 0.0;
    atmosphere.layers[1].extinctionCoefficient = 0.0;
    atmosphere.layers[1].scaleHeight0          = 1.2;
    atmosphere.layers[1].scaleHeight1          = 0.0;
    atmosphere.layers[1].maxDensityAltitude0   = 0.0;
    atmosphere.layers[1].maxDensityAltitude1   = 0.0;
    atmosphere.layers[1].densityTermScale0     = 0.0;
    atmosphere.layers[1].densityTermScale1     = 0.0;
    atmosphere.layers[1].diameter              = 0.8;
    atmosphere.layers[1].densityFunction       = 0;

    // Ozone
    atmosphere.layers[2].scatteringCoefficient = 0.0;
    atmosphere.layers[2].absorptionCoefficient = 0.0;
    atmosphere.layers[2].extinctionCoefficient = 0.0;
    atmosphere.layers[2].scaleHeight0          = 8.0;
    atmosphere.layers[2].scaleHeight1          = 1.0;
    atmosphere.layers[2].maxDensityAltitude0   = 34.0;
    atmosphere.layers[2].maxDensityAltitude1   = 0.0;
    atmosphere.layers[2].densityTermScale0     = 2.0;
    atmosphere.layers[2].densityTermScale1     = 1.0;
    atmosphere.layers[2].diameter              = 1.0;
    atmosphere.layers[2].densityFunction       = 4;
}

float BetaR(in float wavelength) {
    // Returns the cross section in units of m^2
    const float rayleighK = 9.993284137187039e-31;
    return rayleighK * pow(1.0 / (wavelength * 1e-9), 4.0) * 1e3;
}

float BetaM_Preetham(in float wavelength) {
    const float junge = 4.0;

    float c = (0.6544 * TURBIDITY - 0.6510) * 4e-18;
    float K = (0.773335 - 0.00386891 * wavelength) / (1.0 - 0.00546759 * wavelength);
    return 0.434 * c * PI * pow(TAU / (wavelength * 1e-9), junge - 2.0) * K * 1e3;
}

float BetaO_Preetham(in float wavelength) {
    wavelength = wavelength - 390.0;
    float p1 = NormalDistributionPDF(wavelength, 202.0, 15.0) * 14.4;
    float p2 = NormalDistributionPDF(wavelength, 170.0, 10.0) * 6.5;
    float p3 = NormalDistributionPDF(wavelength, 50.0, 20.0) * 3.0;
    float p4 = NormalDistributionPDF(wavelength, 100.0, 25.0) * 7.0;
    float p5 = NormalDistributionPDF(wavelength, 140.0, 30.0) * 20.0;
    float p6 = NormalDistributionPDF(wavelength, 150.0, 10.0) * 3.0;
    float p7 = NormalDistributionPDF(wavelength, 290.0, 30.0) * 12.0;
    float p8 = NormalDistributionPDF(wavelength, 330.0, 80.0) * 10.0;
    float p9 = NormalDistributionPDF(wavelength, 240.0, 20.0) * 13.0;
    float p10 = NormalDistributionPDF(wavelength, 220.0, 10.0) * 2.0;
    float p11 = NormalDistributionPDF(wavelength, 186.0, 8.0) * 1.3;
    return 0.0001 * ((p1 + p2 + p3 + p4 + p5 + p6 + p7 + p8 + p9 + p10 + p11) / 1e20) * 1e3;
}

bool RaySphereIntersection(ray_t ray, sphere_t sphere, out vec2 t) {
    vec3      position = ray.position - sphere.position;
    float    posDotDir = dot(position, normalize(ray.direction));
    float  endDistance = (posDotDir*posDotDir) + sphere.radius*sphere.radius - dot(position, position);

    if (endDistance < 0.0) {
        t = vec2(-1.0);
        return false;
    }

    t.x = -posDotDir + -sqrt(endDistance);
    t.y = -posDotDir +  sqrt(endDistance);

    return true;
}

float ExponentialDensity(float altitude, layer_t layer) {
    return exp(-(altitude - layer.maxDensityAltitude0) / layer.scaleHeight0);
}
float ThinLayerExponentialDensity(float altitude, layer_t layer) {
    return exp(-pow(altitude - layer.maxDensityAltitude0, 2.0) / pow(layer.scaleHeight0, 2.0));
}
float DoubleExponentialDensity(float altitude, layer_t layer) {
    float t1 = layer.densityTermScale0 * exp(-(altitude - layer.maxDensityAltitude0) / layer.scaleHeight0);
    float t2 = layer.densityTermScale1 * exp(-(altitude - layer.maxDensityAltitude1) / layer.scaleHeight1);
    return t1 + t2;
}
float ThinLayerDoubleExponentialDensity(float altitude, layer_t layer) {
    float t1 = layer.densityTermScale0 * exp(-pow(altitude - layer.maxDensityAltitude0, 2.0) / pow(layer.scaleHeight0, 2.0));
    float t2 = layer.densityTermScale1 * exp(-pow(altitude - layer.maxDensityAltitude1, 2.0) / pow(layer.scaleHeight1, 2.0));
    return t1 + t2;
}
float OzoneLikeDensity(float altitude, layer_t layer) {
    float n0 = pow(altitude - layer.maxDensityAltitude0, 2.0) / pow(layer.scaleHeight0, 2.0);
    float n1 = pow(altitude - layer.maxDensityAltitude1, 2.0) / pow(layer.scaleHeight1, 2.0);
    float t1 = layer.densityTermScale0 * exp(-n0 - exp(-n0));
    float t2 = layer.densityTermScale1 * exp(-n1 - exp(-n1));
    return t1 + t2;
}

float AtmosphereTransmittance(atmosphere_t atmosphere, ray_t ray) {
    float rayLength = dot(ray.position, normalize(ray.direction));
          rayLength = sqrt(square(rayLength) + square(atmosphere.outer.radius) - dot(ray.position, ray.position)) - rayLength;
    float  stepSize = rayLength / float(T_STEP_COUNT);
    vec3  increment = normalize(ray.direction) * stepSize;
    vec3   position = ray.position + increment * 0.5;

    float thicknesses[NUMBER_OF_LAYERS];
    for(uint i = 0u; i < NUMBER_OF_LAYERS; ++i) {
        thicknesses[i] = 0.0;
    }
    for(uint i = 0u; i < T_STEP_COUNT; ++i, position += increment) {
        for(uint j = 0u; j < NUMBER_OF_LAYERS; ++j) {
            float density = 0.0;
            switch(atmosphere.layers[j].densityFunction) {
                default : {
                    density = ExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 0 : {
                    density = ExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 1 : {
                    density = ThinLayerExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 2 : {
                    density = DoubleExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 3 : {
                    density = ThinLayerDoubleExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 4 : {
                    density = OzoneLikeDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
            }
            thicknesses[j] += density;
        }
    }

    float opticalDepth = 0.0;
    for(uint i = 0u; i < NUMBER_OF_LAYERS; ++i) {
        opticalDepth += atmosphere.layers[i].extinctionCoefficient * stepSize * thicknesses[i];
    }
    if (opticalDepth != opticalDepth) {
        opticalDepth = 0.0;
    }

    return exp(-opticalDepth);
}

float AtmosphereScattering(atmosphere_t atmosphere, ray_t ray, vec3 lightVector) {
    float densities[NUMBER_OF_LAYERS];
    float cosTheta = dot(ray.direction, lightVector);

    vec2 tOuter = vec2(0.0);
    bool outerSphere = RaySphereIntersection(ray, atmosphere.outer, tOuter);
    vec2 tInner = vec2(0.0);
    bool innerSphere = RaySphereIntersection(ray, atmosphere.inner, tInner);

    vec2 sphereDists = vec2(
        (tInner.y >= 0.0 && tInner.x < 0.0) ? tInner.y : max(tOuter.x, 0.0), 
        (tInner.y >= 0.0 && tInner.x > 0.0) ? tInner.x : tOuter.y
    );

    float stepSize = length(sphereDists.y - sphereDists.x) / float(S_STEP_COUNT);
    vec3 increment = normalize(ray.direction) * stepSize;
    vec3  position = normalize(ray.direction) * sphereDists.x + (increment * 0.5 + ray.position);

    float    scattering = 0.0;
    float transmittance = 1.0;
    for(uint i = 0u; i < S_STEP_COUNT; ++i, position += increment) {
        for(uint j = 0u; j < NUMBER_OF_LAYERS; ++j) {
            float density = 0.0;
            switch(atmosphere.layers[j].densityFunction) {
                default : {
                    density = ExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 0 : {
                    density = ExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 1 : {
                    density = ThinLayerExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 2 : {
                    density = DoubleExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 3 : {
                    density = ThinLayerDoubleExponentialDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
                case 4 : {
                    density = OzoneLikeDensity(length(position) - atmosphere.inner.radius, atmosphere.layers[j]);
                    break;
                }
            }
            densities[j] = density;
            if (densities[j] != densities[j]) {
                densities[j] = 0.0;
            }
        }
        float stepOpticalDepth = 0.0;
        for(uint j = 0u; j < NUMBER_OF_LAYERS; ++j) {
            stepOpticalDepth += atmosphere.layers[j].extinctionCoefficient * (densities[j] * stepSize);
        }
        float         stepTransmittance = clamp(exp(-stepOpticalDepth), 0.0, 1.0);
        float visibleScatteringFraction = transmittance * clamp((stepTransmittance - 1.0) / -stepOpticalDepth, 0.0, 1.0);

        ray_t lightRay = {
            position, 
            normalize(lightVector)
        };
        float lightTransmittance = AtmosphereTransmittance(atmosphere, lightRay);
        float    totalScattering = 0.0;
        for(uint j = 0u; j < NUMBER_OF_LAYERS; ++j) {
            totalScattering += atmosphere.layers[j].scatteringCoefficient * (densities[j] * stepSize) * ApproximateMiePhase(cosTheta, atmosphere.layers[j].diameter);
        }
        float throughput = 1.0;
        scattering    += totalScattering * visibleScatteringFraction * lightTransmittance;
        transmittance *= stepTransmittance;
    }

    return scattering;
}

const mat3 XYZ_to_RGB_d65 = mat3(
	 3.2409699419, -1.5373831776, -0.4986107603,
	-0.9692436363,  1.8759675015,  0.0415550574,
	 0.0556300797, -0.2039769589,  1.0569715142
);

vec3 SpectrumToXYZExact_CIE1931(in float spectrum, in float wavelength) {
    if (wavelength < 360.0 || wavelength > 831.0) {
        return vec3(0.0);
    }
    float n = (wavelength - 360.0);
    int i = int(n);

    int n0 = int(n);
    int n1 = min(n0 + 1, 470);

    vec3 cie0 = texelFetch(CIETexture, ivec2(n0, 0), 0).xyz;
    vec3 cie1 = texelFetch(CIETexture, ivec2(n1, 0), 0).xyz;

    vec3 xyz = mix(cie0, cie1, fract(n));

    xyz = vec3(spectrum * 683.0) * xyz;

    return xyz;
}

void main() {
    ivec2 fragCoord = ivec2(gl_GlobalInvocationID.xy);

    uint frame = fb.frames[fragCoord.x + RenderResolution.x * fragCoord.y];

    uint seed = uint(fragCoord.x) + uint(RenderResolution.x * fragCoord.y);
    InitRand(seed * 725563u + frame);

    vec2 coordinate = vec2(fragCoord) / vec2(RenderResolution);

    vec2  sensorSize = vec2(1e-3 * 36.0, 1e-3 * 27.0);
    vec2 focalLength = (sensorSize * 0.5) / (vec2(float(RenderResolution.x) / float(RenderResolution.y), 1.0) * 2.0 * tan(radians(80.0) / 2.0));

    vec2 sensorUV = coordinate * 2.0 - 1.0;
         sensorUV = sensorUV * (sensorSize / (focalLength * 2.0));

    float wavelength = RandNextF() * 471.0 + 360.0;

    atmosphere_t atmosphere;
    InitializeAtmosphere(atmosphere, vec3(0.0), 6374.0, 110.0, false);

    atmosphere.layers[0].scatteringCoefficient = BetaR(wavelength);
    atmosphere.layers[0].extinctionCoefficient = atmosphere.layers[0].scatteringCoefficient + atmosphere.layers[0].absorptionCoefficient;

    atmosphere.layers[1].scatteringCoefficient = BetaM_Preetham(wavelength) * 0.90;
    atmosphere.layers[1].absorptionCoefficient = BetaM_Preetham(wavelength);
    atmosphere.layers[1].extinctionCoefficient = atmosphere.layers[1].scatteringCoefficient + atmosphere.layers[1].absorptionCoefficient;

    atmosphere.layers[2].scatteringCoefficient = 0.0;
    atmosphere.layers[2].absorptionCoefficient = BetaO_Preetham(wavelength);
    atmosphere.layers[2].extinctionCoefficient = atmosphere.layers[2].scatteringCoefficient + atmosphere.layers[2].absorptionCoefficient;

    ray_t ray;
    ray.position  = vec3(0.0, atmosphere.inner.radius + 1e-3, 0.0);
    ray.direction = normalize(vec3(sensorUV, -1.0));

    float scattering = AtmosphereScattering(atmosphere, ray, normalize(vec3(0.0, 0.2, -1.0)));

    vec3 current = SpectrumToXYZExact_CIE1931(scattering, wavelength) * XYZ_to_RGB_d65;

    vec3 previous = rb.image[fragCoord.x + RenderResolution.x * fragCoord.y].rgb;
    if (frame < 1) {
        previous = vec3(0.0);
    }

    frame += 1;
    rb.image[fragCoord.x + RenderResolution.x * fragCoord.y].rgb = mix(previous, current, 1.0 / float(frame));
    fb.frames[fragCoord.x + RenderResolution.x * fragCoord.y]    = frame;
}
