
import json
import os
import boto3

from decimal import Decimal
from datetime import datetime, timezone
from boto3.dynamodb.conditions import Key


# ==========================================
# CONFIGURATION
# ==========================================

# Set your DynamoDB table name in AWS Lambda
# Environment variables.
#
# Example: DYNAMODB_TABLE = your_table_name
# Do not publish private AWS configuration.

TABLE_NAME = os.environ.get("DYNAMODB_TABLE")

# Set your dashboard origin in AWS Lambda
# Environment variables.
#
# Example: https://your-dashboard-domain.com
# Do not publish your actual dashboard URL here.

ALLOWED_ORIGIN = os.environ.get("ALLOWED_ORIGIN", "")


# ==========================================
# DYNAMODB CONNECTION
# ==========================================

dynamodb = boto3.resource("dynamodb")

table = (
    dynamodb.Table(TABLE_NAME)
    if TABLE_NAME
    else None
)


# ==========================================
# API RESPONSE CONFIGURATION
# ==========================================

HEADERS = {
    "Content-Type": "application/json",
    "Access-Control-Allow-Origin": ALLOWED_ORIGIN,
    "Access-Control-Allow-Headers": "Content-Type",
    "Access-Control-Allow-Methods": "GET,POST,OPTIONS"
}


# ==========================================
# RESPONSE FUNCTIONS
# ==========================================

def decimal_default(obj):

    if isinstance(obj, Decimal):
        return float(obj)

    raise TypeError("Type not serializable")


def response(status, data):

    return {
        "statusCode": status,
        "headers": HEADERS,
        "body": json.dumps(
            data,
            default=decimal_default
        )
    }


# ==========================================
# MAIN LAMBDA HANDLER
# ==========================================

def lambda_handler(event, context):

    try:

        if table is None:
            return response(500, {
                "error": "Backend configuration unavailable"
            })

        method = event.get("httpMethod", "POST")

        # ==================================
        # CORS PREFLIGHT REQUEST
        # ==================================

        if method == "OPTIONS":

            return response(200, {
                "message": "OK"
            })

        # ==================================
        # GET SENSOR READINGS
        # ==================================

        if method == "GET":

            results = []

            partition_keys = [
                "GROUND#KALOOR",
                "TEST#KALOOR"
            ]

            for pk in partition_keys:

                result = table.query(
                    KeyConditionExpression=
                    Key("PK").eq(pk) &
                    Key("SK").begins_with("READING#"),

                    ScanIndexForward=False,
                    Limit=20
                )

                results.extend(
                    result.get("Items", [])
                )

            results.sort(
                key=lambda x: x.get("timestamp", ""),
                reverse=True
            )

            return response(200, {
                "readings": results[:20],
                "count": min(len(results), 20)
            })

        # ==================================
        # POST SENSOR READINGS
        # ==================================

        if method != "POST":

            return response(405, {
                "error": "Method not allowed"
            })

        body = event

        if "body" in event:

            body = event["body"]

            if isinstance(body, str):
                body = json.loads(body)

        required_fields = [
            "temperature",
            "humidity",
            "pm25",
            "pm10"
        ]

        if not all(
            field in body
            for field in required_fields
        ):

            return response(400, {
                "error": "Missing sensor data"
            })

        test_mode = body.get(
            "test_mode",
            False
        )

        timestamp = datetime.now(
            timezone.utc
        ).isoformat()

        item = {

            "PK": (
                "TEST#KALOOR"
                if test_mode
                else "GROUND#KALOOR"
            ),

            "SK": "READING#" + timestamp,

            "entity_type": "SENSOR_READING",

            "data_source": (
                "SIMULATED_TEST"
                if test_mode
                else "OWN_SENSOR"
            ),

            "temperature": Decimal(
                str(body["temperature"])
            ),

            "humidity": Decimal(
                str(body["humidity"])
            ),

            "pm25": Decimal(
                str(body["pm25"])
            ),

            "pm10": Decimal(
                str(body["pm10"])
            ),

            "timestamp": timestamp
        }

        table.put_item(
            Item=item
        )

        return response(200, {
            "message": "Reading saved successfully",
            "timestamp": timestamp
        })

    except Exception:

        print("Request processing failed")

        return response(500, {
            "error": "Internal server error"
        })
