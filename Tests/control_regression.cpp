// Regression through the original DSP renderer. No JUCE or audio device required.
#include "../Source/dsp/JawbrqrPresets.h"
#include <cstdio>
#include <vector>
#include <array>
#include <cmath>
#include <algorithm>

using namespace jw;
static constexpr int sr=44100, frames=32768;
struct Result { std::vector<float> mono; double rms=0, peak=0; };
static Result render(Params p, float wheel=0)
{
    Engine e; e.params=p; e.prepare(sr,64); e.modWheel=wheel;
    Result r; r.mono.reserve(frames);
    e.noteOn(36,.9f);
    float l[64],rr[64];
    for(int n=0;n<frames;n+=64) {
        if(n==24576)e.noteOff(36);
        e.process(l,rr,64,128,0,false,nullptr,nullptr);
        for(int i=0;i<64;++i) {
            float x=(l[i]+rr[i])*.5f;
            r.mono.push_back(x);
            r.peak=std::max(r.peak,(double)std::max(std::abs(l[i]),std::abs(rr[i])));
            r.rms+=x*x;
        }
    }
    r.rms=std::sqrt(r.rms/frames); return r;
}
static double difference(const Result& a,const Result& b)
{
    double sum=0,ref=0;
    for(size_t i=0;i<a.mono.size();++i) {
        double d=a.mono[i]-b.mono[i];sum+=d*d;ref+=a.mono[i]*a.mono[i]+b.mono[i]*b.mono[i];
    }
    return std::sqrt(sum/std::max(1e-12,ref));
}
// Timbre/temporal profile: relative band energy at several windows, with amplitude normalized.
// An exact duplicate at a different gain has distance ~0. This is a regression proxy,
// not a claim of human-perceived audio quality.
static std::vector<double> fingerprint(const Result& r)
{
    std::vector<double> fp;
    const int win=1024;
    const double freq[]={45,65,92,130,184,260,368,520,736,1040,1472,2080,2944,4160,5888,8320};
    for(int off: {0,4096,8192,16384,24576,28672}) {
        double norm=1e-10,energy=0;
        std::array<double,16> bands{};
        for(size_t b=0;b<bands.size();++b) {
            double re=0,im=0;
            for(int n=0;n<win;++n) {
                double x=r.mono[off+n]*(.5-.5*std::cos(kTwoPi*n/(win-1)));
                double a=kTwoPi*freq[b]*n/sr;
                re+=x*std::cos(a);im+=x*std::sin(a);
                if(b==0)energy+=x*x;
            }
            bands[b]=re*re+im*im;norm+=bands[b];
        }
        for(double x:bands)fp.push_back(std::sqrt(x/norm)*std::sqrt(energy/(win*r.rms*r.rms+1e-10)));
    }
    return fp;
}
int main()
{
    int fails=0;auto check=[&](bool ok,const char* name){printf("%s %s\n",ok?"PASS":"FAIL",name);if(!ok)++fails;};
    std::vector<std::vector<double>> fps;
    double minWheel=10,minX=10,minY=10;
    for(int i=0;i<numPresets();++i) {
        Params p;applyPreset(i,p);Result a=render(p);fps.push_back(fingerprint(a));
        auto w=render(p,1);Params x=p,y=p;x[P_XY_X]=1;y[P_XY_Y]=1;
        double dw=difference(a,w),dx=difference(a,render(x)),dy=difference(a,render(y));
        minWheel=std::min(minWheel,dw);minX=std::min(minX,dx);minY=std::min(minY,dy);
        bool ok=std::isfinite(a.rms)&&a.rms>.004 && a.peak<=1 && dw>.035 && dx>.02 && dy>.02;
        printf("%s %02d %-18s RMS %.3f WHEEL %.3f X %.3f Y %.3f\n",ok?"PASS":"FAIL",i+1,presetName(i),a.rms,dw,dx,dy);
        if(!ok)++fails;
    }
    double closest=100;int ca=0,cb=0;
    for(int i=0;i<numPresets();++i)for(int j=i+1;j<numPresets();++j) {
        double dot=0,aa=0,bb=0;
        for(size_t k=0;k<fps[i].size();++k){
            dot+=fps[i][k]*fps[j][k];aa+=fps[i][k]*fps[i][k];bb+=fps[j][k]*fps[j][k];
        }
        double dist=1-dot/std::sqrt(std::max(1e-16,aa*bb));
        if(dist<closest){closest=dist;ca=i;cb=j;}
    }
    printf("Closest normalized spectral/time profiles: %s / %s, distance %.3f\n",presetName(ca),presetName(cb),closest);
    check(closest>.025,"no near-identical normalized preset profiles");
    printf("Minimum control responses: modwheel %.3f, X %.3f, Y %.3f\n",minWheel,minX,minY);
    // Envelope and matrix regression
    Params base;applyInitPreset(base);
    Params shortEnv=base,longEnv=base;
    shortEnv[P_AMP_A]=.001f;longEnv[P_AMP_A]=.6f;
    check(difference(render(shortEnv),render(longEnv))>.25,"amp attack changes audio");
    shortEnv=longEnv=base;shortEnv[P_FLTA_ENV]=.8f;longEnv[P_FLTA_ENV]=.8f;shortEnv[P_FENV_D]=.02f;longEnv[P_FENV_D]=1.5f;
    check(difference(render(shortEnv),render(longEnv))>.05,"filter decay changes audio");
    shortEnv=longEnv=base;shortEnv[P_PITCH_ENV]=24;longEnv[P_PITCH_ENV]=24;
    shortEnv[P_MENV_D]=.04f;longEnv[P_MENV_D]=.8f;
    check(difference(render(shortEnv),render(longEnv))>.1,"pitch envelope changes audio");
    shortEnv=longEnv=base;shortEnv[P_JAW_AMOUNT]=longEnv[P_JAW_AMOUNT]=.8f;
    shortEnv[P_JAW_MIX]=0;longEnv[P_JAW_MIX]=1;
    check(difference(render(shortEnv),render(longEnv))>.1,"jaw wet/dry changes audio");
    // Check MIDI sustain and chord memory release
    Engine e;e.params=base;e.params[P_VOICE_MODE]=2;e.params[P_CHORD_ON]=1;e.params[P_CHORD_TYPE]=1;
    e.prepare(sr,64);e.noteOn(36,.9);float l[64],r[64];e.process(l,r,64,120,0,false,nullptr,nullptr);
    check(e.activeVoiceCount==3,"chord memory triggers all three voices");
    e.setSustain(true);e.noteOff(36);check(e.numHeld==3,"sustain holds chord");e.setSustain(false);check(e.numHeld==0,"pedal releases chord");
    for(int i=0;i<1000;++i)e.process(l,r,64,120,0,false,nullptr,nullptr);
    check(e.activeVoiceCount==0,"no hanging chord notes");
    return fails?1:0;
}
