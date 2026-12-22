#include <hls_stream.h>
#include <ap_axi_sdata.h>

#define TAPS 27
#define N 4000
#define __GMP_LIBGMP_DLL 1
typedef ap_axis <32,0,0,0> axis_t;

void fir_hls(hls::stream<axis_t> &in_stream,
		 hls::stream<axis_t> &out_stream);

int main (){
	const double PI= 3.14159265358979323846;
	const int coeffs[TAPS]= {21,11,-11,-19,-14,20,36,16,-43,-70,-18,128,281,351,281,128,-18,-70,-43,16,36,20,-14,-19,-11,11,21
};
	hls::stream<axis_t> in_stream, out_stream ;
	int samples[N];
	for (int n=0; n<N; n++){
		double t = (double)n /200e6;

		samples[n] = (int)(10000.0*cos(2.0*PI*10e6*t) + 10000.0 *cos(2.0*PI*90e6*t));

		axis_t pkt;
		pkt.data= samples[n];
		pkt.keep= 0xF;
		pkt.strb= 0xF;
		pkt.last= (n==N-1)? 1:0;
		in_stream.write(pkt);
	}
	fir_hls(in_stream, out_stream);

	int errors=0;
	for(int n=0; n<N; n++){
		int expected =0;
		for (int k=0; k< TAPS; k++){
			if (n-k >=0)
				expected += coeffs[k] * samples[n-k];

		}
		axis_t out_pkt =out_stream.read();
		if((int)out_pkt.data != expected)errors++;
	}

	std::cout <<(errors == 0?
			"PASS:ALL 4000 SAMPLES MACTHED.": "FAIL") <<std::endl;
}
