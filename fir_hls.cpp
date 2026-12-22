#include <hls_stream.h>
#include <ap_axi_sdata.h>

#define TAPS 27
#define N 4000

typedef ap_axis <32,0,0,0> axis_t;

void fir_hls(hls::stream<axis_t>& in_stream,
		 hls::stream<axis_t>& out_stream) {
#pragma HLS INTERFACE axis port= in_stream
#pragma HLS INTERFACE axis port= out_stream
#pragma HLS INTERFACE ap_ctrl_none port= return


const int coeffs[TAPS]= {21,11,-11,-19,-14,20,36,16,-43,-70,-18,128,281,351,281,128,-18,-70,-43,16,36,20,-14,-19,-11,11,21};
int shift_reg[TAPS]={0};

sample_loop:
for(int n=0; n<N; n++){
	axis_t in_pkt = in_stream.read();

	shift_loop:
	for (int i= TAPS -1; i>0; i--){
		shift_reg[i]= shift_reg[i-1];
	}
	shift_reg[0]=in_pkt.data;

	int acc=0;
	mac_loop:
	for(int i=0; i< TAPS; i++) {
		acc +=shift_reg[i] * coeffs[i];

	}

axis_t out_pkt;
out_pkt.data= acc;
out_pkt.keep= 0xF;
out_pkt.strb= 0XF;
out_pkt.last= (n == N-1)? 1:0;
out_stream.write(out_pkt);
}
}
