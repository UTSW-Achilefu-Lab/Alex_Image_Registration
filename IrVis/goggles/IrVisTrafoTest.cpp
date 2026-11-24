// This code performs a projective transformation stored in IrVisTrago.yml 
// on 10 sample images (NIR) and superimposes the result with 10 partner 
// images (visible).
// The few lines that are essential to applying this transformation are
// indicated by comments.
// Search for "Essential Step" in code.
//
#define KEY_LEFT_ARROW		65361
#define KEY_UP_ARROW		65362
#define KEY_RIGHT_ARROW		65363
#define KEY_DOWN_ARROW		65364

#include <iostream>
#include <string>
#include "opencv2/opencv.hpp" // this one is working under Opencv 4.2.0, may need to be changed for different version
#include "opencv2/core/core.hpp"
#include <opencv2/aruco.hpp>
#include <opencv2/aruco/dictionary.hpp>
#include "opencv2/imgproc/imgproc.hpp"
//#include "opencv2/highgui/highgui.hpp"
#include "opencv2/video/video.hpp"
#include "opencv2/imgcodecs/imgcodecs.hpp"
using namespace cv; using namespace std;





bool mouse_down = false;

int ImageDims[2];
void redden( Mat & src, Mat & dst );


Point2f getPoint ( vector<int> & markerIds, vector< vector< Point2f > > & points, int mid, int corner ); 


int main(int argc, char** argv) {
    std::string filename1 = "./Charuco/Snap_20221102144_CAV_LasOff_1_0RAW.png";
    std::string filename2 = "./Charuco/Snap_20221102144_CAV_LasOff_1_1RAW.png";

    // Essential Step 1:
    // Load the transformation.
	FileStorage fs( "IrVisTrafo.yml", FileStorage::READ);
	Mat trafo ;
	fs["transformation"]>>trafo;
	fs.release();	
    // Essential Step 1 end.

    
	namedWindow("im1", WINDOW_AUTOSIZE);
	namedWindow("im2", WINDOW_AUTOSIZE);
	namedWindow("super", WINDOW_AUTOSIZE);
	

       for( int p=1; p<=10; p++){
	    std::stringstream file1, file2;
		   file1<< "./Charuco/Snap_20221102144_CAV_LasOff_";
	    	   file2<< "./Charuco/Snap_20221102144_CAV_LasOff_";

	    file1<< p<<"_0RAW.png";
	    file2<< p<<"_1RAW.png";
 	
		    
	    Mat im1 = imread(file1.str());
   	    Mat im2 = imread(file2.str());
	    Mat output(im1);
		    
		imshow( "im1", im1);
		imshow( "im2", im2);

		if(p==1) cout<<"image size : "<<im1.size()<<endl;
		    
		//Essential step 2:
		//perform the transformation and apply the supperposition:
		warpPerspective(im1, im1, trafo, im1.size());
		redden( im1, im1 ); //Apply some color scheme.
		addWeighted( im1, 0.6, im2, 0.4 , 0.0, output );
		//Essential Step 2 end.

		imshow("super", output);

		stringstream filename;
		filename<<"./Charuco/super"<<p<<".png";
		imwrite(filename.str(), output);


		int myKey=-1;
		while(myKey ==-1)
			myKey = waitKeyEx(1);


       }



    }

void redden( Mat & src, Mat & dst ){

Mat grey;

cv::cvtColor(src, grey, COLOR_BGR2GRAY);
cv::cvtColor(grey, dst, COLOR_GRAY2RGB);

for(int i=0; i<dst.rows; i++)
    for(int j=0; j<dst.cols; j++) 
    {
        dst.at<cv::Vec3b>(i,j)[0]=0;
        dst.at<cv::Vec3b>(i,j)[1]=0;
    }

}

Point2f getPoint ( vector<int> & markerIds, vector< vector< Point2f > > & points, int mid, int corner ){

Point2f p(0,0);
int i;

for (i=0; i<markerIds.size(); i++)
	if( mid==markerIds[i] ) break;

if( i==markerIds.size() )
	return p;

p=points[i][corner];

return p;


}
